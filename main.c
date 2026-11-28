/*
 * Football Club Manager - Data Structures project (C)
 *
 *   Arrays + Pointers : squad, loan players, 4-3-3 pitch (2D array of pointers)
 *   Stack             : undo for substitutions, event log, infix->postfix rating
 *   Linked List       : season fixtures, substitutes bench
 *   Complexity        : operation counting demo + Big-O notes
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include "player.h"
#include "stack.h"
#include "linkedlist.h"
#include "rating.h"
#include "complexity.h"
#include "util.h"

#define UNDO_CAP 20
#define LOG_CAP  50

/* ------------------------- global state ------------------------- */
static Player     squad[MAX_PLAYERS];      /* fixed array: pointers to it stay valid */
static int        squadCount = 0;
static Player     loaned[MAX_PLAYERS];
static int        loanCount = 0;
static Player    *formation[F_ROWS][F_COLS];
static int        lineupSet = 0;
static BenchNode *bench = NULL;
static Match     *matches = NULL;
static Stack      undoStack;
static Stack      eventLog;

/* ------------------------- helpers ------------------------- */

static void logEvent(const char *fmt, ...)
{
    Action a;
    va_list ap;

    memset(&a, 0, sizeof a);
    a.type = ACT_EVENT;
    va_start(ap, fmt);
    vsnprintf(a.desc, sizeof a.desc, fmt, ap);
    va_end(ap);

    if (stackIsFull(&eventLog)) stackDropOldest(&eventLog);
    stackPush(&eventLog, a);
}

static int idExists(int id)
{
    return searchById(squad, squadCount, id, NULL) >= 0 ||
           searchById(loaned, loanCount, id, NULL) >= 0;
}

static void resetAll(void)
{
    benchFreeAll(bench);
    matchFreeAll(matches);
    bench = NULL;
    matches = NULL;
    squadCount = loanCount = 0;
    lineupSet = 0;
    formationClear(formation);
    stackInit(&undoStack, UNDO_CAP);
    stackInit(&eventLog, LOG_CAP);
}

static int isValidPos(const char *s)
{
    return strcmp(s, "GK") == 0 || strcmp(s, "DEF") == 0 ||
           strcmp(s, "MID") == 0 || strcmp(s, "ATT") == 0;
}

/* Reads all fields of one player. Returns 1 on success. */
static int readPlayer(Player *p)
{
    char tmp[16];
    size_t i;

    memset(p, 0, sizeof *p);
    p->id = readInt("ID: ");
    if (p->id <= 0) {
        printf("  ID must be a positive number.\n");
        return 0;
    }
    if (idExists(p->id)) {
        printf("  This ID is already used.\n");
        return 0;
    }
    readLine("Name: ", p->name, sizeof p->name);
    if (p->name[0] == '\0') {
        printf("  Name cannot be empty.\n");
        return 0;
    }
    for (;;) {
        readLine("Position (GK/DEF/MID/ATT): ", tmp, sizeof tmp);
        for (i = 0; tmp[i]; i++) tmp[i] = (char)toupper((unsigned char)tmp[i]);
        if (isValidPos(tmp)) break;
        printf("  Invalid position.\n");
    }
    strcpy(p->pos, tmp);
    p->speed   = readIntRange("Speed (0-100): ", 0, 100);
    p->goals   = readIntRange("Goals: ", 0, 999);
    p->assists = readIntRange("Assists: ", 0, 999);
    p->cards   = readIntRange("Cards: ", 0, 999);
    return 1;
}

/* ------------------------- players ------------------------- */

static void menuAddPlayer(void)
{
    Player p;
    int rc;

    if (!readPlayer(&p)) return;
    rc = addPlayer(squad, &squadCount, p);
    if (rc == 1) {
        printf("Player added.\n");
        logEvent("Signed player %s (ID %d)", p.name, p.id);
    } else if (rc == 0) {
        printf("Squad is full (%d players).\n", MAX_PLAYERS);
    } else {
        printf("Duplicate ID.\n");
    }
}

static void menuSearch(void)
{
    int choice, idx, cmp = 0;

    printf("Search by: 1) ID  2) Name\n");
    choice = readIntRange("Choice: ", 1, 2);
    if (choice == 1) {
        int id = readInt("ID: ");
        idx = searchById(squad, squadCount, id, &cmp);
    } else {
        char name[NAME_LEN];
        readLine("Name: ", name, sizeof name);
        idx = searchByName(squad, squadCount, name, &cmp);
    }
    if (idx < 0) {
        printf("Not found (%d comparisons).\n", cmp);
    } else {
        printf("Found at index %d after %d comparison(s):\n", idx, cmp);
        printPlayerHeader();
        printPlayer(&squad[idx]);
    }
}

static void menuUpgrade(void)
{
    int id = readInt("Player ID: ");
    int idx = searchById(squad, squadCount, id, NULL);
    Player *p;
    int ds, dg, da, dc;

    if (idx < 0) {
        printf("No such player.\n");
        return;
    }
    p = &squad[idx];                      /* work through a pointer */
    printf("Enter changes (negative values decrease):\n");
    ds = readIntRange("  speed   +/- : ", -100, 100);
    dg = readIntRange("  goals   +/- : ", -999, 999);
    da = readIntRange("  assists +/- : ", -999, 999);
    dc = readIntRange("  cards   +/- : ", -999, 999);
    upgradePlayer(p, ds, dg, da, dc);
    printf("Updated:\n");
    printPlayerHeader();
    printPlayer(p);
    logEvent("Updated stats of %s (ID %d)", p->name, p->id);
}

static void menuAddLoan(void)
{
    Player p;
    int rc;

    if (!readPlayer(&p)) return;
    rc = addPlayer(loaned, &loanCount, p);
    if (rc == 1) {
        printf("Loan player added.\n");
        logEvent("Loan player %s (ID %d) joined", p.name, p.id);
    } else {
        printf("Loan list is full.\n");
    }
}

static void menuMerged(void)
{
    int n;
    Player *m = mergePlayers(squad, squadCount, loaned, loanCount, &n);

    if (m == NULL && (squadCount + loanCount) > 0) {
        printf("Out of memory.\n");
        return;
    }
    printAllPlayers(m, n, "Full roster (squad + loan, sorted by ID)");
    free(m);
}

/* ------------------------- lineup ------------------------- */

static void menuSetLineup(void)
{
    int r, c, ok;

    if (squadCount < 11) {
        printf("You need at least 11 players in the squad (now %d).\n", squadCount);
        return;
    }
    printAllPlayers(squad, squadCount, "Squad");
    if (!fillFormation(formation, squad, squadCount)) {
        printf("Cancelled.\n");
        lineupSet = 0;
        return;
    }
    lineupSet = 1;

    /* players that are now on the pitch must leave the bench */
    for (r = 0; r < F_ROWS; r++)
        for (c = 0; c < FORMATION_433[r]; c++)
            bench = benchRemove(bench, formation[r][c]->id, &ok);

    stackInit(&undoStack, UNDO_CAP);       /* old undo history is no longer valid */
    printFormation(formation);
    logEvent("Starting XI selected (4-3-3)");
}

static void menuShowFormation(void)
{
    if (!lineupSet) {
        printf("No starting XI yet (option 7).\n");
        return;
    }
    printFormation(formation);
}

static void menuAddBench(void)
{
    int id, idx, ok;

    id = readInt("Player ID to add to the bench: ");
    idx = searchById(squad, squadCount, id, NULL);
    if (idx < 0) {
        printf("No such player in the squad.\n");
        return;
    }
    if (lineupSet && formationFind(formation, id, NULL, NULL)) {
        printf("This player is on the pitch.\n");
        return;
    }
    if (benchFind(bench, id) != NULL) {
        printf("Already on the bench.\n");
        return;
    }
    bench = benchAddEnd(bench, &squad[idx], &ok);
    if (!ok) {
        printf("Out of memory.\n");
        return;
    }
    printf("%s added to the bench.\n", squad[idx].name);
    logEvent("%s moved to the bench", squad[idx].name);
}

static void menuSubstitute(void)
{
    int r, c, outId, inId, ok;
    Player *outP, *inP;
    Action a;

    if (!lineupSet) {
        printf("Set the starting XI first (option 7).\n");
        return;
    }
    if (bench == NULL) {
        printf("The bench is empty.\n");
        return;
    }
    printFormation(formation);
    benchPrint(bench);

    outId = readInt("Player OUT (on the pitch) ID: ");
    if (!formationFind(formation, outId, &r, &c)) {
        printf("This player is not on the pitch.\n");
        return;
    }
    inId = readInt("Player IN (from the bench) ID: ");
    inP = benchFind(bench, inId);
    if (inP == NULL) {
        printf("This player is not on the bench.\n");
        return;
    }
    outP = formation[r][c];
    if (strcmp(outP->pos, inP->pos) != 0)
        printf("Note: positions differ (%s -> %s).\n", outP->pos, inP->pos);

    /* add first, so that a failed malloc leaves everything unchanged */
    bench = benchAddEnd(bench, outP, &ok);
    if (!ok) {
        printf("Out of memory.\n");
        return;
    }
    bench = benchRemove(bench, inId, &ok);
    formation[r][c] = inP;

    memset(&a, 0, sizeof a);
    a.type = ACT_SUB;
    a.outId = outP->id;
    a.inId = inP->id;
    a.row = r;
    a.col = c;
    snprintf(a.desc, sizeof a.desc, "SUB: %s OUT, %s IN", outP->name, inP->name);

    if (!stackPush(&undoStack, a))
        printf("Warning: undo stack is full (Stack Overflow) - this change cannot be undone.\n");
    logEvent("%s", a.desc);

    printf("Substitution done: %s OUT, %s IN.\n", outP->name, inP->name);
    printFormation(formation);
}

static void menuUndo(void)
{
    Action a;
    int io, ii, ok;

    if (!stackPop(&undoStack, &a)) {
        printf("Nothing to undo (Stack Underflow - the stack is empty).\n");
        return;
    }
    io = searchById(squad, squadCount, a.outId, NULL);
    ii = searchById(squad, squadCount, a.inId, NULL);
    if (io < 0 || ii < 0 || formation[a.row][a.col] != &squad[ii]) {
        printf("Cannot undo: the lineup changed in the meantime.\n");
        return;
    }
    bench = benchAddEnd(bench, &squad[ii], &ok);
    if (!ok) {
        printf("Out of memory.\n");
        stackPush(&undoStack, a);          /* put it back */
        return;
    }
    bench = benchRemove(bench, a.outId, &ok);
    formation[a.row][a.col] = &squad[io];

    printf("Undone: %s is back on the pitch, %s is back on the bench.\n",
           squad[io].name, squad[ii].name);
    logEvent("UNDO: %s back IN, %s back OUT", squad[io].name, squad[ii].name);
    printFormation(formation);
}

/* ------------------------- season ------------------------- */

static void readResult(Match *m)
{
    m->goalsFor     = readIntRange("  Our goals      : ", 0, 99);
    m->goalsAgainst = readIntRange("  Opponent goals : ", 0, 99);
    m->played = 1;
}

static void menuAddMatch(void)
{
    char opp[NAME_LEN];
    int round, ok;
    Match *m;

    readLine("Opponent name: ", opp, sizeof opp);
    if (opp[0] == '\0') {
        printf("Name cannot be empty.\n");
        return;
    }
    round = matchNextRound(matches);
    matches = matchAddEnd(matches, round, opp, &ok);
    if (!ok) {
        printf("Out of memory.\n");
        return;
    }
    printf("Match added as round %d.\n", round);
    logEvent("Fixture added: round %d vs %s", round, opp);

    if (readIntRange("Enter the result now? (1 = yes, 0 = no): ", 0, 1)) {
        m = matchFind(matches, round);
        readResult(m);
        logEvent("Result: round %d vs %s  %d-%d", round, opp, m->goalsFor, m->goalsAgainst);
    }
}

static void menuUpdateMatch(void)
{
    int round = readInt("Round number: ");
    Match *m = matchFind(matches, round);

    if (m == NULL) {
        printf("No such round.\n");
        return;
    }
    printf("Round %d vs %s\n", m->round, m->opponent);
    readResult(m);
    logEvent("Result: round %d vs %s  %d-%d", m->round, m->opponent, m->goalsFor, m->goalsAgainst);
    printf("Result saved.\n");
}

static void menuDeleteMatch(void)
{
    int round = readInt("Round number to delete: ");
    int ok;

    matches = matchDelete(matches, round, &ok);
    if (ok) {
        printf("Round %d deleted.\n", round);
        logEvent("Fixture round %d deleted", round);
    } else {
        printf("No such round.\n");
    }
}

/* ------------------------- analysis ------------------------- */

static void menuRating(void)
{
    int id = readInt("Player ID: ");
    int idx = searchById(squad, squadCount, id, NULL);
    char formula[100], infix[256], postfix[512];
    int result = 0, rc;

    if (idx < 0) {
        printf("No such player.\n");
        return;
    }
    printf("Variables: g = goals, a = assists, c = cards, s = speed\n");
    printf("Default formula: %s\n", DEFAULT_RATING_FORMULA);
    readLine("Formula (Enter = default): ", formula, sizeof formula);
    if (formula[0] == '\0')
        strcpy(formula, DEFAULT_RATING_FORMULA);

    rc = ratingCompute(formula, &squad[idx], infix, sizeof infix,
                       postfix, sizeof postfix, &result);
    if (rc != RATING_OK) {
        printf("Error: %s\n", ratingErrorText(rc));
        return;
    }
    printf("\nPlayer  : %s\n", squad[idx].name);
    printf("Infix   : %s\n", infix);
    printf("Postfix : %s\n", postfix);
    printf("Rating  : %d\n", result);
    logEvent("Rating of %s = %d", squad[idx].name, result);
}

static void menuEventLog(void)
{
    Action top;

    printf("\n=== Event Log (newest first) ===\n");
    if (stackIsEmpty(&eventLog)) {
        printf("(no events)\n");
        return;
    }
    stackPrint(&eventLog);
    if (stackPeek(&eventLog, &top))
        printf("Latest (peek): %s\n", top.desc);
}

/* ------------------------- demo data ------------------------- */

static void loadDemo(void)
{
    static const Player demo[] = {
        {  1, "Hassan",  "GK",  62,  0, 0, 1 },
        {  2, "Tarek",   "DEF", 70,  1, 2, 3 },
        {  3, "Omar",    "DEF", 72,  0, 3, 2 },
        {  4, "Samy",    "DEF", 68,  2, 1, 4 },
        {  5, "Youssef", "DEF", 75,  1, 4, 1 },
        {  6, "Karim",   "MID", 80,  5, 9, 2 },
        {  7, "Mostafa", "MID", 78,  4, 7, 3 },
        {  8, "Adel",    "MID", 82,  6, 8, 1 },
        {  9, "Ziad",    "ATT", 88, 14, 5, 0 },
        { 10, "Ramy",    "ATT", 90, 18, 7, 2 },
        { 11, "Nabil",   "ATT", 85, 11, 6, 1 },
        { 12, "Wael",    "GK",  58,  0, 0, 0 },
        { 13, "Hany",    "DEF", 66,  0, 1, 1 },
        { 14, "Sherif",  "MID", 77,  3, 5, 2 },
        { 15, "Fady",    "MID", 74,  2, 3, 0 },
        { 16, "Marwan",  "ATT", 83,  9, 4, 1 }
    };
    static const Player loan[] = {
        { 101, "Bilal", "DEF", 71, 1, 1, 2 },
        { 102, "Tamer", "MID", 76, 3, 6, 1 },
        { 103, "Ehab",  "ATT", 84, 8, 2, 0 }
    };
    static const char *opps[] = { "Al Nasr", "Green Hawks", "Blue Stars", "Red Lions", "Golden Eagles" };
    static const int gf[] = { 2, 0, 1 };
    static const int ga[] = { 1, 0, 3 };
    int i, r, c, k = 0, ok;

    resetAll();
    for (i = 0; i < (int)(sizeof demo / sizeof demo[0]); i++)
        addPlayer(squad, &squadCount, demo[i]);
    for (i = 0; i < (int)(sizeof loan / sizeof loan[0]); i++)
        addPlayer(loaned, &loanCount, loan[i]);

    /* starting XI = players 1..11 in order, bench = players 12..16 */
    for (r = 0; r < F_ROWS; r++)
        for (c = 0; c < FORMATION_433[r]; c++)
            formation[r][c] = &squad[k++];
    lineupSet = 1;
    for (i = 11; i < squadCount; i++)
        bench = benchAddEnd(bench, &squad[i], &ok);

    for (i = 0; i < 5; i++) {
        Match *m;
        matches = matchAddEnd(matches, i + 1, opps[i], &ok);
        if (i < 3) {
            m = matchFind(matches, i + 1);
            m->played = 1;
            m->goalsFor = gf[i];
            m->goalsAgainst = ga[i];
        }
    }
    logEvent("Demo data loaded");
    printf("Demo data loaded: 16 players, 3 loan players, XI + bench, 5 fixtures.\n");
}

/* ------------------------- menu ------------------------- */

static void printMenu(void)
{
    printf("\n================ FOOTBALL CLUB MANAGER ================\n");
    printf(" --- Players (Arrays / Pointers) ---\n");
    printf("  1) Add player            2) Show all players\n");
    printf("  3) Search player         4) Update player stats (pointer)\n");
    printf("  5) Add loan player       6) Show merged roster\n");
    printf(" --- Lineup (2D array / Stack / Linked List) ---\n");
    printf("  7) Set starting XI       8) Show formation\n");
    printf("  9) Add player to bench  10) Show bench\n");
    printf(" 11) Make substitution    12) UNDO last substitution\n");
    printf(" --- Season (Linked List) ---\n");
    printf(" 13) Add match            14) Show fixtures & table\n");
    printf(" 15) Enter/update result  16) Delete match\n");
    printf(" --- Analysis (Stack / Complexity) ---\n");
    printf(" 17) Player rating (infix -> postfix)\n");
    printf(" 18) Event log            19) Complexity demo\n");
    printf(" 20) Load demo data\n");
    printf("  0) Exit\n");
    printf("=======================================================\n");
}

int main(void)
{
    int choice;

    resetAll();
    printf("Welcome, Coach!  (tip: option 20 loads ready-made demo data)\n");

    do {
        printMenu();
        choice = readIntRange("Choice: ", 0, 20);
        switch (choice) {
        case 1:  menuAddPlayer(); break;
        case 2:  printAllPlayers(squad, squadCount, "Squad"); break;
        case 3:  menuSearch(); break;
        case 4:  menuUpgrade(); break;
        case 5:  menuAddLoan(); break;
        case 6:  menuMerged(); break;
        case 7:  menuSetLineup(); break;
        case 8:  menuShowFormation(); break;
        case 9:  menuAddBench(); break;
        case 10: benchPrint(bench); break;
        case 11: menuSubstitute(); break;
        case 12: menuUndo(); break;
        case 13: menuAddMatch(); break;
        case 14: matchPrintAll(matches); break;
        case 15: menuUpdateMatch(); break;
        case 16: menuDeleteMatch(); break;
        case 17: menuRating(); break;
        case 18: menuEventLog(); break;
        case 19: complexityDemo(); break;
        case 20: loadDemo(); break;
        default: break;
        }
    } while (choice != 0);

    /* release all dynamic memory before leaving */
    benchFreeAll(bench);
    matchFreeAll(matches);
    printf("Goodbye!\n");
    return 0;
}
