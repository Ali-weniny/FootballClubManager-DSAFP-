#ifndef PLAYER_H
#define PLAYER_H

/* ---- Chapter 3: Arrays / Pointers ---- */

#define MAX_PLAYERS 30
#define NAME_LEN    30
#define POS_LEN     4
#define F_ROWS      4   /* GK, DEF, MID, ATT */
#define F_COLS      4   /* max players in one row */

typedef struct {
    int  id;
    char name[NAME_LEN];
    char pos[POS_LEN];      /* GK / DEF / MID / ATT */
    int  speed;             /* 0..100 */
    int  goals;
    int  assists;
    int  cards;
} Player;

/* 4-3-3 formation: number of players in each row of the 2D array */
extern const int   FORMATION_433[F_ROWS];
extern const char *ROW_NAMES[F_ROWS];

/* ---- 1D array operations ---- */
/* returns 1 = added, 0 = array full, -1 = duplicate id */
int  addPlayer(Player arr[], int *count, Player p);
void printPlayerHeader(void);
void printPlayer(const Player *p);
void printAllPlayers(const Player arr[], int count, const char *title);

/* linear search; returns index or -1. 'comparisons' may be NULL */
int  searchById(const Player arr[], int count, int id, int *comparisons);
int  searchByName(const Player arr[], int count, const char *name, int *comparisons);

/* merge two arrays into a NEW dynamic array sorted by id (caller must free) */
Player *mergePlayers(const Player a[], int na, const Player b[], int nb, int *outCount);

/* modify a player THROUGH A POINTER (no copy) */
void upgradePlayer(Player *p, int dSpeed, int dGoals, int dAssists, int dCards);

/* ---- 2D array: the starting XI on the pitch (array of Player pointers) ---- */
void formationClear(Player *f[F_ROWS][F_COLS]);
/* row/col may be NULL. returns 1 if player id is on the pitch */
int  formationFind(Player *f[F_ROWS][F_COLS], int id, int *row, int *col);
/* asks the user for 11 ids; returns 1 on success, 0 if cancelled */
int  fillFormation(Player *f[F_ROWS][F_COLS], Player squad[], int count);
void printFormation(Player *f[F_ROWS][F_COLS]);

#endif
