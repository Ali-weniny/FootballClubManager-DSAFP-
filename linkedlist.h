#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "player.h"

/* ---- Chapter 5: Linked List ----
 * 1) Season fixtures   : singly linked list of Match nodes
 * 2) Substitutes bench : singly linked list of BenchNode (stores Player*)
 */

/* ---------- Season fixtures ---------- */
typedef struct Match {
    int  round;
    char opponent[NAME_LEN];
    int  played;                 /* 0 = not played yet */
    int  goalsFor, goalsAgainst;
    struct Match *next;
} Match;

/* All functions return the (possibly new) head. 'ok' reports success. */
Match *matchAddEnd(Match *head, int round, const char *opponent, int *ok);
Match *matchFind(Match *head, int round);
Match *matchDelete(Match *head, int round, int *ok);
int    matchCount(const Match *head);
int    matchNextRound(const Match *head);
void   matchPrintAll(const Match *head);
void   matchFreeAll(Match *head);

/* ---------- Bench ---------- */
typedef struct BenchNode {
    Player *p;                   /* points to an entry of the squad array */
    struct BenchNode *next;
} BenchNode;

BenchNode *benchAddEnd(BenchNode *head, Player *p, int *ok);
BenchNode *benchRemove(BenchNode *head, int id, int *ok);
Player    *benchFind(const BenchNode *head, int id);
void       benchPrint(const BenchNode *head);
void       benchFreeAll(BenchNode *head);

#endif
