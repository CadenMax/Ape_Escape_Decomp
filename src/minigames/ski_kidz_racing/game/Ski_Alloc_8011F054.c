#include "ctx.h"

typedef struct Block {
    struct Block *next;
    s32 size;
} Block;

extern Block *D_800BCF80_heapHead;
extern u8 *D_800BCF84_heapEnd;
extern u8 *D_800BCF88_heapHigh;

void *Ski_Alloc_8011F054(s32 size) {
    Block *cur;
    Block *next;
    Block *blk;
    u8 *limit;

    size = (size + 0xB) & ~3;
    cur = D_800BCF80_heapHead;
    do {
        next = cur->next;
        blk = (Block *)((u8 *)cur + cur->size);
        limit = (u8 *)next;
        if (next == 0) {
            limit = D_800BCF84_heapEnd;
        }
        if (!(limit - (u8 *)blk < size)) {
            blk->next = next;
            blk->size = size;
            if (cur != blk) {
                cur->next = blk;
            }
            if (D_800BCF88_heapHigh < (u8 *)cur + size) {
                D_800BCF88_heapHigh = (u8 *)cur + size;
            }
            return (u8 *)blk + 8;
        }
        cur = next;
    } while (next != 0);
    return 0;
}
