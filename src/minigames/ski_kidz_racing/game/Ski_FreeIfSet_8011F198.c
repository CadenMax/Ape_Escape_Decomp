#include "ctx.h"

typedef struct Block {
    struct Block *next;
    s32 size;
} Block;

extern Block *D_801404B8_heapHead;
extern u8 *D_801404BC_heapEnd;
extern s32 D_801404B0_lastFileSize;
typedef struct {
    s16 flag;
    s16 pad[5];
} Panic;

extern Panic D_801FFFFF_heapPanic;
#define HEAP_PANIC() (D_801FFFFF_heapPanic.flag = 0)

void Ski_FreeIfSet_8011F198(void *ptr) {
    // never used: reserves its bytes of the frame, which the other locals' stack offsets need; needed for the byte match
    Block save[2];
    Block *blk;
    Block *cur;
    Block *next;

    if (ptr == 0) {
        return;
    }

    blk = (Block *)ptr - 1;
    cur = D_801404B8_heapHead;
    // goto loop: as a for/while loop, loop.c hoists the HEAP_PANIC address out of the search; needed for the byte match
search:
    if (cur == blk) {
        if (cur->size == 0) {
            HEAP_PANIC();
        }

        cur->size = 0;
        goto merge;
    }

    cur = cur->next;
    if (cur == 0) {
        HEAP_PANIC();
    }

    goto search;
merge:
    cur = D_801404B8_heapHead;
    while ((next = cur->next) != 0) {
        if (next->size == 0) {
            cur->next = next->next;
        } else {
            cur = next;
        }
    }
}

s32 func_8011F238(void) {
    return D_801404B0_lastFileSize;
}
