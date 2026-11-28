#ifndef STACK_H
#define STACK_H

/* ---- Chapter 4: Stack (array based) ----
 * Used twice in the project:
 *   1) Undo stack  -> last substitution can be undone
 *   2) Event log   -> newest event is shown first (LIFO)
 */

#define STACK_MAX 100

typedef enum { ACT_SUB, ACT_EVENT } ActionType;

typedef struct {
    ActionType type;
    int  outId;     /* player who left the pitch  (ACT_SUB) */
    int  inId;      /* player who came in         (ACT_SUB) */
    int  row, col;  /* slot on the pitch          (ACT_SUB) */
    char desc[80];  /* human readable text */
} Action;

typedef struct {
    Action items[STACK_MAX];
    int top;         /* index of the top element, -1 when empty */
    int capacity;    /* logical capacity (<= STACK_MAX) */
} Stack;

void stackInit(Stack *s, int capacity);
int  stackIsEmpty(const Stack *s);
int  stackIsFull(const Stack *s);
int  stackPush(Stack *s, Action a);          /* 0 on Stack Overflow  */
int  stackPop(Stack *s, Action *out);        /* 0 on Stack Underflow */
int  stackPeek(const Stack *s, Action *out); /* top element, no removal */
void stackDropOldest(Stack *s);              /* helper for the event log */
void stackPrint(const Stack *s);             /* top -> bottom */

#endif
