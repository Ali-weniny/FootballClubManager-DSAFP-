#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "player.h"
#include "util.h"

const int   FORMATION_433[F_ROWS] = { 1, 4, 3, 3 };
const char *ROW_NAMES[F_ROWS]     = { "GK", "DEF", "MID", "ATT" };

/* ------------------------------------------------------------------ */
/*  1D array: add / print                                              */
/* ------------------------------------------------------------------ */

int addPlayer(Player arr[], int *count, Player p)
{
    int i;
    if (*count >= MAX_PLAYERS) return 0;
    for (i = 0; i < *count; i++)
        if (arr[i].id == p.id) return -1;
    arr[*count] = p;
    (*count)++;
    return 1;
}

void printPlayerHeader(void)
{
    printf("%-5s %-20s %-4s %6s %6s %8s %6s\n",
           "ID", "Name", "Pos", "Speed", "Goals", "Assists", "Cards");
    printf("---------------------------------------------------------------\n");
}

void printPlayer(const Player *p)
{
    printf("%-5d %-20s %-4s %6d %6d %8d %6d\n",
           p->id, p->name, p->pos, p->speed, p->goals, p->assists, p->cards);
}

void printAllPlayers(const Player arr[], int count, const char *title)
{
    int i;
    printf("\n=== %s (%d) ===\n", title, count);
    if (count == 0) {
        printf("(empty)\n");
        return;
    }
    printPlayerHeader();
    for (i = 0; i < count; i++)
        printPlayer(&arr[i]);
}

/* ------------------------------------------------------------------ */
/*  Searching (linear search, O(n))                                    */
/* ------------------------------------------------------------------ */

int searchById(const Player arr[], int count, int id, int *comparisons)
{
    int i, cmp = 0;
    for (i = 0; i < count; i++) {
        cmp++;
        if (arr[i].id == id) {
            if (comparisons) *comparisons = cmp;
            return i;
        }
    }
    if (comparisons) *comparisons = cmp;
    return -1;
}

static int equalsIgnoreCase(const char *a, const char *b)
{
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

int searchByName(const Player arr[], int count, const char *name, int *comparisons)
{
    int i, cmp = 0;
    for (i = 0; i < count; i++) {
        cmp++;
        if (equalsIgnoreCase(arr[i].name, name)) {
            if (comparisons) *comparisons = cmp;
            return i;
        }
    }
    if (comparisons) *comparisons = cmp;
    return -1;
}

/* ------------------------------------------------------------------ */
/*  Merging arrays (dynamic memory) + insertion sort by id             */
/* ------------------------------------------------------------------ */

Player *mergePlayers(const Player a[], int na, const Player b[], int nb, int *outCount)
{
    int total = na + nb, i, j;
    Player *m;

    *outCount = 0;
    if (total == 0) return NULL;

    m = (Player *)malloc((size_t)total * sizeof(Player));
    if (m == NULL) return NULL;            /* always check malloc */

    for (i = 0; i < na; i++) m[i] = a[i];
    for (j = 0; j < nb; j++) m[na + j] = b[j];

    /* insertion sort by id */
    for (i = 1; i < total; i++) {
        Player key = m[i];
        j = i - 1;
        while (j >= 0 && m[j].id > key.id) {
            m[j + 1] = m[j];
            j--;
        }
        m[j + 1] = key;
    }

    *outCount = total;
    return m;
}

/* ------------------------------------------------------------------ */
/*  Pointers: modify the player in place                               */
/* ------------------------------------------------------------------ */

static int clampMin0(int v) { return v < 0 ? 0 : v; }

void upgradePlayer(Player *p, int dSpeed, int dGoals, int dAssists, int dCards)
{
    p->speed   += dSpeed;
    if (p->speed > 100) p->speed = 100;
    p->speed   = clampMin0(p->speed);
    p->goals   = clampMin0(p->goals   + dGoals);
    p->assists = clampMin0(p->assists + dAssists);
    p->cards   = clampMin0(p->cards   + dCards);
}

/* ------------------------------------------------------------------ */
/*  2D array: the pitch (4-3-3)                                        */
/* ------------------------------------------------------------------ */

void formationClear(Player *f[F_ROWS][F_COLS])
{
    int r, c;
    for (r = 0; r < F_ROWS; r++)
        for (c = 0; c < F_COLS; c++)
            f[r][c] = NULL;
}

int formationFind(Player *f[F_ROWS][F_COLS], int id, int *row, int *col)
{
    int r, c;
    for (r = 0; r < F_ROWS; r++)
        for (c = 0; c < FORMATION_433[r]; c++)
            if (f[r][c] != NULL && f[r][c]->id == id) {
                if (row) *row = r;
                if (col) *col = c;
                return 1;
            }
    return 0;
}

int fillFormation(Player *f[F_ROWS][F_COLS], Player squad[], int count)
{
    int r, c;

    formationClear(f);
    printf("Enter the player ID for each slot (-1 to cancel).\n");
    for (r = 0; r < F_ROWS; r++) {
        for (c = 0; c < FORMATION_433[r]; c++) {
            for (;;) {
                char prompt[48];
                int id, idx;
                snprintf(prompt, sizeof prompt, "  %s #%d -> ID: ", ROW_NAMES[r], c + 1);
                id = readInt(prompt);
                if (id == -1) {
                    formationClear(f);
                    return 0;
                }
                idx = searchById(squad, count, id, NULL);
                if (idx < 0) {
                    printf("    No player with this ID.\n");
                    continue;
                }
                if (formationFind(f, id, NULL, NULL)) {
                    printf("    Player already in the lineup.\n");
                    continue;
                }
                f[r][c] = &squad[idx];    /* store a POINTER to the squad entry */
                break;
            }
        }
    }
    return 1;
}

void printFormation(Player *f[F_ROWS][F_COLS])
{
    int r, c;
    printf("\n=== Starting XI (4-3-3) ===\n");
    printf("+----------------------------------------------+\n");
    for (r = F_ROWS - 1; r >= 0; r--) {          /* attackers on top */
        printf("| %-4s ", ROW_NAMES[r]);
        for (c = 0; c < FORMATION_433[r]; c++) {
            if (f[r][c])
                printf("[%2d %-9.9s] ", f[r][c]->id, f[r][c]->name);
            else
                printf("[--  empty  ] ");
        }
        printf("\n");
    }
    printf("+----------------------------------------------+\n");
}
