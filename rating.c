#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "rating.h"

#define ST_MAX 64

static int precedence(char op)
{
    return (op == '*' || op == '/') ? 2 : 1;
}

static int emit(char *out, size_t *k, size_t size, char ch)
{
    if (*k + 1 >= size) return 0;
    out[(*k)++] = ch;
    return 1;
}

/* Replace g/a/c/s with the player's numbers: "(g*4+a*3)-c" -> "(5*4+3*3)-1" */
static int substituteVars(const char *formula, const Player *p, char *out, size_t size)
{
    size_t k = 0;
    const char *f;

    for (f = formula; *f; f++) {
        char ch = (char)tolower((unsigned char)*f);
        if (ch == 'g' || ch == 'a' || ch == 'c' || ch == 's') {
            char num[16];
            const char *q;
            int v = (ch == 'g') ? p->goals
                  : (ch == 'a') ? p->assists
                  : (ch == 'c') ? p->cards
                  :               p->speed;
            snprintf(num, sizeof num, "%d", v);
            for (q = num; *q; q++)
                if (!emit(out, &k, size, *q)) return RATING_ERR_LONG;
        } else {
            if (!emit(out, &k, size, *f)) return RATING_ERR_LONG;
        }
    }
    out[k] = '\0';
    return RATING_OK;
}

/* Infix -> Postfix (operator stack) */
static int toPostfix(const char *in, char *out, size_t size)
{
    char st[ST_MAX];
    int top = -1;
    size_t k = 0;
    const char *p = in;

    while (*p) {
        if (isspace((unsigned char)*p)) {
            p++;
        } else if (isdigit((unsigned char)*p)) {
            while (isdigit((unsigned char)*p))
                if (!emit(out, &k, size, *p++)) return RATING_ERR_LONG;
            if (!emit(out, &k, size, ' ')) return RATING_ERR_LONG;
        } else if (*p == '(') {
            if (top >= ST_MAX - 1) return RATING_ERR_LONG;
            st[++top] = '(';                          /* push */
            p++;
        } else if (*p == ')') {
            while (top >= 0 && st[top] != '(') {      /* pop until '(' */
                if (!emit(out, &k, size, st[top--])) return RATING_ERR_LONG;
                if (!emit(out, &k, size, ' '))       return RATING_ERR_LONG;
            }
            if (top < 0) return RATING_ERR_PAREN;     /* no matching '(' */
            top--;                                    /* discard '(' */
            p++;
        } else if (*p == '+' || *p == '-' || *p == '*' || *p == '/') {
            while (top >= 0 && st[top] != '(' && precedence(st[top]) >= precedence(*p)) {
                if (!emit(out, &k, size, st[top--])) return RATING_ERR_LONG;
                if (!emit(out, &k, size, ' '))       return RATING_ERR_LONG;
            }
            if (top >= ST_MAX - 1) return RATING_ERR_LONG;
            st[++top] = *p;                           /* push operator */
            p++;
        } else {
            return RATING_ERR_CHAR;
        }
    }
    while (top >= 0) {                                /* flush the stack */
        if (st[top] == '(') return RATING_ERR_PAREN;
        if (!emit(out, &k, size, st[top--])) return RATING_ERR_LONG;
        if (!emit(out, &k, size, ' '))       return RATING_ERR_LONG;
    }
    out[k] = '\0';
    return RATING_OK;
}

/* Postfix evaluation (operand stack) */
static int evalPostfix(const char *post, int *result)
{
    int st[ST_MAX];
    int top = -1;
    const char *p = post;

    while (*p) {
        if (isspace((unsigned char)*p)) {
            p++;
        } else if (isdigit((unsigned char)*p)) {
            int v = 0;
            while (isdigit((unsigned char)*p))
                v = v * 10 + (*p++ - '0');
            if (top >= ST_MAX - 1) return RATING_ERR_LONG;
            st[++top] = v;                            /* push operand */
        } else {
            int a, b, r;
            if (top < 1) return RATING_ERR_SYNTAX;    /* stack underflow */
            b = st[top--];
            a = st[top--];
            switch (*p) {
            case '+': r = a + b; break;
            case '-': r = a - b; break;
            case '*': r = a * b; break;
            case '/':
                if (b == 0) return RATING_ERR_DIV0;
                r = a / b;
                break;
            default: return RATING_ERR_CHAR;
            }
            st[++top] = r;
            p++;
        }
    }
    if (top != 0) return RATING_ERR_SYNTAX;
    *result = st[0];
    return RATING_OK;
}

int ratingCompute(const char *formula, const Player *p,
                  char *infixOut, size_t infixSize,
                  char *postfixOut, size_t postfixSize,
                  int *result)
{
    int rc = substituteVars(formula, p, infixOut, infixSize);
    if (rc != RATING_OK) return rc;
    rc = toPostfix(infixOut, postfixOut, postfixSize);
    if (rc != RATING_OK) return rc;
    return evalPostfix(postfixOut, result);
}

const char *ratingErrorText(int code)
{
    switch (code) {
    case RATING_ERR_CHAR:   return "unknown character (allowed: digits, g a c s, + - * / and parentheses)";
    case RATING_ERR_PAREN:  return "unbalanced parentheses";
    case RATING_ERR_SYNTAX: return "malformed expression";
    case RATING_ERR_DIV0:   return "division by zero";
    case RATING_ERR_LONG:   return "expression is too long";
    default:                return "ok";
    }
}
