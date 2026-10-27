// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_strcat
#define DECLARES_D_801404C0_heapHigh
#include "ctx.h"
#include "minigame_heap.h"
#include "ski.h"

// Declared as returning void and taking argument 2 as s32 (Sony's declaration in libc.h: char *strcat(char *, char *)):
// the shipped code in this file needs it.
extern void strcat(char *, s32);

// Declared as `Block *D_801404C0_heapHigh` (ski.h declares `u8 *D_801404C0_heapHigh`): the shipped code in this file
// needs it.
extern Block *D_801404C0_heapHigh;

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern Block **D_801404C4_heapHeadPtr;

void Ski_InitHeap_8011F5C8(void) {
    Block *b = (Block *)0x80181000;

    D_801404B8_heapHead = b;
    D_801404C0_heapHigh = b;
    D_801404BC_heapEnd = (u8 *)0x801E8000;
    *(s32 *)&b->next = 0;
    b->size = 0;
    D_801404C4_heapHeadPtr = &D_801404B8_heapHead;
}

char *Ski_MakeCdPath_8011F5FC(s32 name) {
    D_80178170_pathBuf[0] = D_80100340_cdPrefix[0];
    strcat(D_80178170_pathBuf[0].s, name);
    return D_80178170_pathBuf[0].s;
}
