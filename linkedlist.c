#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "linkedlist.h"

/* ================================================================== */
/*  Season fixtures                                                    */
/* ================================================================== */

/* Insert a node at the END of the list: O(n) because we traverse */
Match *matchAddEnd(Match *head, int round, const char *opponent, int *ok)
{
    Match *n, *cur;

    n = (Match *)malloc(sizeof(Match));
    if (n == NULL) {                       /* allocation failed */
        *ok = 0;
        return head;
    }
    n->round = round;
    strncpy(n->opponent, opponent, NAME_LEN - 1);
    n->opponent[NAME_LEN - 1] = '\0';
    n->played = 0;
    n->goalsFor = n->goalsAgainst = 0;
    n->next = NULL;

    *ok = 1;
    if (head == NULL) return n;            /* list was empty */

    cur = head;
    while (cur->next != NULL)              /* traverse to the last node */
        cur = cur->next;
    cur->next = n;
    return head;
}

Match *matchFind(Match *head, int round)
{
    Match *cur;
    for (cur = head; cur != NULL; cur = cur->next)
        if (cur->round == round) return cur;
    return NULL;
}

Match *matchDelete(Match *head, int round, int *ok)
{
    Match *cur = head, *prev = NULL;

    *ok = 0;
    while (cur != NULL && cur->round != round) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) return head;          /* not found */

    if (prev == NULL) head = cur->next;    /* deleting the head */
    else              prev->next = cur->next;
    free(cur);
    *ok = 1;
    return head;
}

int matchCount(const Match *head)
{
    int n = 0;
    for (; head != NULL; head = head->next) n++;
    return n;
}

int matchNextRound(const Match *head)
{
    int mx = 0;
    for (; head != NULL; head = head->next)
        if (head->round > mx) mx = head->round;
    return mx + 1;
}

void matchPrintAll(const Match *head)
{
    int pts = 0, gf = 0, ga = 0, w = 0, d = 0, l = 0;
    const Match *cur;

    printf("\n=== Season Fixtures (%d matches) ===\n", matchCount(head));
    if (head == NULL) {
        printf("(no matches yet)\n");
        return;
    }
    printf("%-6s %-22s %-8s %-6s\n", "Round", "Opponent", "Score", "Result");
    printf("---------------------------------------------\n");
    for (cur = head; cur != NULL; cur = cur->next) {   /* traversal */
        if (cur->played) {
            char res = 'D';
            if (cur->goalsFor > cur->goalsAgainst)      { res = 'W'; w++; pts += 3; }
            else if (cur->goalsFor < cur->goalsAgainst) { res = 'L'; l++; }
            else                                        { d++; pts += 1; }
            gf += cur->goalsFor;
            ga += cur->goalsAgainst;
            printf("%-6d %-22s %d - %-4d %-6c\n",
                   cur->round, cur->opponent, cur->goalsFor, cur->goalsAgainst, res);
        } else {
            printf("%-6d %-22s %-8s %-6s\n", cur->round, cur->opponent, "-", "TBD");
        }
    }
    printf("---------------------------------------------\n");
    printf("W:%d D:%d L:%d | GF:%d GA:%d | Points: %d\n", w, d, l, gf, ga, pts);
}

void matchFreeAll(Match *head)
{
    while (head != NULL) {
        Match *next = head->next;
        free(head);
        head = next;
    }
}

/* ================================================================== */
/*  Bench                                                              */
/* ================================================================== */

BenchNode *benchAddEnd(BenchNode *head, Player *p, int *ok)
{
    BenchNode *n, *cur;

    n = (BenchNode *)malloc(sizeof(BenchNode));
    if (n == NULL) {
        *ok = 0;
        return head;
    }
    n->p = p;
    n->next = NULL;
    *ok = 1;

    if (head == NULL) return n;
    cur = head;
    while (cur->next != NULL) cur = cur->next;
    cur->next = n;
    return head;
}

BenchNode *benchRemove(BenchNode *head, int id, int *ok)
{
    BenchNode *cur = head, *prev = NULL;

    *ok = 0;
    while (cur != NULL && cur->p->id != id) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) return head;

    if (prev == NULL) head = cur->next;
    else              prev->next = cur->next;
    free(cur);
    *ok = 1;
    return head;
}

Player *benchFind(const BenchNode *head, int id)
{
    for (; head != NULL; head = head->next)
        if (head->p->id == id) return head->p;
    return NULL;
}

void benchPrint(const BenchNode *head)
{
    int n = 0;
    const BenchNode *cur;

    printf("\n=== Bench ===\n");
    if (head == NULL) {
        printf("(empty)\n");
        return;
    }
    printPlayerHeader();
    for (cur = head; cur != NULL; cur = cur->next) {
        printPlayer(cur->p);
        n++;
    }
    printf("(%d substitutes)\n", n);
}

void benchFreeAll(BenchNode *head)
{
    while (head != NULL) {
        BenchNode *next = head->next;
        free(head);
        head = next;
    }
}
