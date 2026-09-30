#include "ctx.h"

typedef struct Block {
    struct Block *next;
    s32 size;
} Block;

typedef struct Str17 {
    char s[17];
} Str17;

extern Block *D_800BCF80;
extern u8 *D_800BCF84;
extern Block *D_800BCF88;
extern Block **D_800BCF8C;
extern Str17 D_80100340[];
extern Str17 D_80178170[];
extern void func_80123998(char *, s32);

void Ski_InitHeap_8011F5C8(void) {
    Block *b = (Block *)0x80181000;

    D_800BCF80 = b;
    D_800BCF88 = b;
    D_800BCF84 = (u8 *)0x801E8000;
    ((s32 *)b)[0] = 0;
    ((s32 *)b)[1] = 0;
    D_800BCF8C = &D_800BCF80;
}

char *func_8011F5FC(s32 arg0) {
    D_80178170[0] = D_80100340[0];
    func_80123998(D_80178170[0].s, arg0);
    return D_80178170[0].s;
}
