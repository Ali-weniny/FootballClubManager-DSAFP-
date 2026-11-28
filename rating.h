#ifndef RATING_H
#define RATING_H

#include <stddef.h>
#include "player.h"

/* ---- Chapter 4: Infix / Postfix with a Stack ----
 * A player's rating comes from a formula typed as an INFIX expression.
 * Variables: g = goals, a = assists, c = cards, s = speed
 * The formula is converted to POSTFIX using an operator stack,
 * then evaluated using an operand stack.
 */

#define DEFAULT_RATING_FORMULA "(g*4+a*3)-c"

enum {
    RATING_OK = 0,
    RATING_ERR_CHAR,     /* unknown character      */
    RATING_ERR_PAREN,    /* unbalanced parentheses */
    RATING_ERR_SYNTAX,   /* malformed expression   */
    RATING_ERR_DIV0,     /* division by zero       */
    RATING_ERR_LONG      /* expression too long    */
};

int         ratingCompute(const char *formula, const Player *p,
                          char *infixOut, size_t infixSize,
                          char *postfixOut, size_t postfixSize,
                          int *result);
const char *ratingErrorText(int code);

#endif
