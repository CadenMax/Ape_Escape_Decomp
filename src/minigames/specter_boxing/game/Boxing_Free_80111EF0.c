#include "ctx.h"

typedef struct Block {
    struct Block *next;
    s32 size;
} Block;

extern Block *D_800BCF08_heapHead;
extern u8 *D_800BCF0C_heapEnd;
extern s32 D_800BCF00_lastFileSize;
typedef struct {
    s16 flag;
    s16 pad[5];
} Panic;

extern Panic D_801FFFFF_heapPanic;
#define HEAP_PANIC() (D_801FFFFF_heapPanic.flag = 0)

void Boxing_Free_80111EF0(void *ptr) {
    Block save[2];
    Block *blk;
    Block *cur;
    Block *next;

    if (ptr == 0) {
        return;
    }
    blk = (Block *)((u8 *)ptr - 8);
    cur = D_800BCF08_heapHead;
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
    cur = D_800BCF08_heapHead;
scan:
    next = cur->next;
    if (next == 0) {
        return;
    }
    if (next->size == 0) {
        cur->next = next->next;
    } else {
        cur = next;
    }
    goto scan;
}

s32 func_80111F90(void) {
    return D_800BCF00_lastFileSize;
}

void func_80111F9C(void *ptr) {
    Block save[2];
    Block *blk;
    Block *cur;
    Block *next;

    blk = (Block *)((u8 *)ptr - 8);
    cur = D_800BCF08_heapHead;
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
    cur = D_800BCF08_heapHead;
scan:
    next = cur->next;
    if (next == 0) {
        return;
    }
    if (next->size == 0) {
        cur->next = next->next;
    } else {
        cur = next;
    }
    goto scan;
}
