#include <stdio.h>
#include "stack.h"

void stackInit(Stack *s, int capacity)
{
    if (capacity > STACK_MAX) capacity = STACK_MAX;
    if (capacity < 1) capacity = 1;
    s->top = -1;
    s->capacity = capacity;
}

int stackIsEmpty(const Stack *s)
{
    return s->top == -1;
}

int stackIsFull(const Stack *s)
{
    return s->top == s->capacity - 1;
}

int stackPush(Stack *s, Action a)
{
    if (stackIsFull(s)) return 0;          /* Stack Overflow */
    s->items[++s->top] = a;
    return 1;
}

int stackPop(Stack *s, Action *out)
{
    if (stackIsEmpty(s)) return 0;         /* Stack Underflow */
    *out = s->items[s->top--];
    return 1;
}

int stackPeek(const Stack *s, Action *out)
{
    if (stackIsEmpty(s)) return 0;
    *out = s->items[s->top];
    return 1;
}

/* Used only by the event log so it never stops recording:
 * removes the bottom (oldest) element by shifting everything down. */
void stackDropOldest(Stack *s)
{
    int i;
    if (stackIsEmpty(s)) return;
    for (i = 0; i < s->top; i++)
        s->items[i] = s->items[i + 1];
    s->top--;
}

void stackPrint(const Stack *s)
{
    int i, n = 1;
    for (i = s->top; i >= 0; i--)
        printf("  %2d. %s\n", n++, s->items[i].desc);
}
