#include "ctx.h"

typedef struct Block {
    struct Block *next;
    s32 size;
} Block;

typedef struct Str17 {
    char s[17];
} Str17;

extern Block *D_801404B8_heapHead;
extern u8 *D_801404BC_heapEnd;
extern Block *D_801404C0_heapHigh;
extern Block **D_801404C4_heapHeadPtr;
extern Str17 D_80100340_cdPrefix[];
extern Str17 D_80178170_pathBuf[];
extern void func_80123998(char *, s32);

void Ski_InitHeap_8011F5C8(void) {
    Block *b = (Block *)0x80181000;

    D_801404B8_heapHead = b;
    D_801404C0_heapHigh = b;
    D_801404BC_heapEnd = (u8 *)0x801E8000;
    ((s32 *)b)[0] = 0;
    ((s32 *)b)[1] = 0;
    D_801404C4_heapHeadPtr = &D_801404B8_heapHead;
}

char *func_8011F5FC(s32 name) {
    D_80178170_pathBuf[0] = D_80100340_cdPrefix[0];
    func_80123998(D_80178170_pathBuf[0].s, name);
    return D_80178170_pathBuf[0].s;
}
