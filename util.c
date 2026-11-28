#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "util.h"

int readInt(const char *prompt)
{
    char buf[64];
    char *end;
    long v;

    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        if (!fgets(buf, sizeof buf, stdin)) {
            printf("\nInput closed. Bye.\n");
            exit(0);
        }
        v = strtol(buf, &end, 10);
        if (end != buf) {
            while (*end == ' ' || *end == '\t') end++;
            if (*end == '\n' || *end == '\r' || *end == '\0')
                return (int)v;
        }
        printf("  Please enter a valid number.\n");
    }
}

int readIntRange(const char *prompt, int lo, int hi)
{
    for (;;) {
        int v = readInt(prompt);
        if (v >= lo && v <= hi) return v;
        printf("  Value must be between %d and %d.\n", lo, hi);
    }
}

void readLine(const char *prompt, char *buf, size_t size)
{
    size_t n;

    printf("%s", prompt);
    fflush(stdout);
    if (!fgets(buf, (int)size, stdin)) {
        printf("\nInput closed. Bye.\n");
        exit(0);
    }
    n = strlen(buf);
    while (n > 0 && (buf[n - 1] == '\n' || buf[n - 1] == '\r'))
        buf[--n] = '\0';
}
