#ifndef UTIL_H
#define UTIL_H

#include <stddef.h>

/* Safe console input helpers (no scanf pitfalls). */
int  readInt(const char *prompt);
int  readIntRange(const char *prompt, int lo, int hi);
void readLine(const char *prompt, char *buf, size_t size);

#endif
