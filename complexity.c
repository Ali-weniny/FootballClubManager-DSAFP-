#include <stdio.h>
#include <stdlib.h>
#include "complexity.h"

typedef struct LNode {
    int v;
    struct LNode *next;
} LNode;

static void freeList(LNode *h)
{
    while (h) {
        LNode *n = h->next;
        free(h);
        h = n;
    }
}

void complexityDemo(void)
{
    static const int sizes[] = { 10, 100, 1000, 10000 };
    int s;

    printf("\n=== Complexity Analysis: Array vs Linked List ===\n");
    printf("Counting the REAL number of operations for each case.\n\n");
    printf("%-8s | %-14s %-14s | %-16s %-16s\n",
           "n", "Array search", "List search", "Array insert@0", "List insert@0");
    printf("%-8s | %-14s %-14s | %-16s %-16s\n",
           "", "(worst case)", "(worst case)", "(shifts)", "(operations)");
    printf("---------+------------------------------+-----------------------------------\n");

    for (s = 0; s < (int)(sizeof sizes / sizeof sizes[0]); s++) {
        int n = sizes[s], i, target = n - 1;
        int *arr = (int *)malloc((size_t)(n + 1) * sizeof(int));
        LNode *head = NULL, *tail = NULL, *cur;
        long arrCmp = 0, listCmp = 0, arrShift = 0, listOps = 0;
        int failed = 0;

        if (arr == NULL) {
            printf("Out of memory.\n");
            return;
        }

        /* build the array and the list with the same values 0..n-1 */
        for (i = 0; i < n; i++) {
            LNode *node = (LNode *)malloc(sizeof(LNode));
            if (node == NULL) { failed = 1; break; }
            node->v = i;
            node->next = NULL;
            if (tail == NULL) head = node; else tail->next = node;
            tail = node;
            arr[i] = i;
        }
        if (failed) {
            printf("Out of memory.\n");
            freeList(head);
            free(arr);
            return;
        }

        /* worst-case linear search: the target is the LAST element */
        for (i = 0; i < n; i++) {
            arrCmp++;
            if (arr[i] == target) break;
        }
        for (cur = head; cur != NULL; cur = cur->next) {
            listCmp++;
            if (cur->v == target) break;
        }

        /* insert at the front: the array must shift every element */
        for (i = n; i > 0; i--) {
            arr[i] = arr[i - 1];
            arrShift++;
        }
        arr[0] = -1;

        /* the list only changes one pointer */
        {
            LNode *node = (LNode *)malloc(sizeof(LNode));
            if (node != NULL) {
                node->v = -1;
                node->next = head;
                head = node;
                listOps = 1;
            }
        }

        printf("%-8d | %-14ld %-14ld | %-16ld %-16ld\n",
               n, arrCmp, listCmp, arrShift, listOps);

        freeList(head);
        free(arr);
    }

    printf("\nSummary (Big-O):\n");
    printf("  Access array[i] ........ O(1)     Access i-th list node ... O(n)\n");
    printf("  Linear search .......... O(n)     (array and list alike)\n");
    printf("  Insert at front ........ array O(n) / list O(1)\n");
    printf("  Insert at end .......... array O(1) if space / list O(n) without tail pointer\n");
    printf("  Stack push / pop / peek  O(1)\n");
}
