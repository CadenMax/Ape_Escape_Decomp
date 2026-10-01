#include "ctx.h"

typedef struct Block {
    struct Block *next;
    s32 size;
} Block;

extern Block *D_800BCF08_heapHead;
extern u8 *D_800BCF0C_heapEnd;
extern Block **D_800BCF10_heapHeadPtr;
typedef struct {
    s16 flag;
    s16 pad[5];
} Panic;

extern Panic D_801FFFFF_heapPanic;
#define HEAP_PANIC() (D_801FFFFF_heapPanic.flag = 0)

void Boxing_InitHeap_80111D90(void) {
    Block *b = (Block *)0x80172000;

    D_800BCF08_heapHead = b;
    D_800BCF0C_heapEnd = (u8 *)0x801E4000;
    ((s32 *)b)[0] = 0;
    ((s32 *)b)[1] = 0;
    D_800BCF10_heapHeadPtr = &D_800BCF08_heapHead;
}

void *func_80111DC0(s32 size) {
    Block *cur;
    Block *next;
    Block *blk;
    u8 *limit;

    size = (size + 0xB) & ~3;
    cur = D_800BCF08_heapHead;
    do {
        next = cur->next;
        blk = (Block *)((u8 *)cur + cur->size);
        limit = (u8 *)next;
        if (next == 0) {
            limit = D_800BCF0C_heapEnd;
        }
        if (!(limit - (u8 *)blk < size)) {
            blk->next = next;
            blk->size = size;
            if (cur != blk) {
                cur->next = blk;
            }
            return (u8 *)blk + 8;
        }
        cur = next;
    } while (next != 0);
    return 0;
}

void func_80111E28(void *ptr) {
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
