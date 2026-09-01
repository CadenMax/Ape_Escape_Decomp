#include "ctx.h"

typedef struct {
    u32 tag;
    u32 code[5];
} Prim24;

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 pad[16496];
} Elem;

typedef struct {
    s32 unk0;
    Prim24 *unk4;
    s32 unk8;
    s32 unkC;
    u8 pad10[0x70];
    Elem elems[1];
} Ctx;

extern Ctx D_800EC410;

void func_8013F058(void) {
    s32 idx;
    u32 bit;
    Prim24 *p;
    Elem *e;

    idx = D_800EC410.unk0 & 0x1F;
    bit = D_800EC410.unk0 & 8;
    if (idx >= 0x10) {
        idx = 0x1F - idx;
    }
    idx = idx * 8 + 0x60;
    p = D_800EC410.unk4;
    e = &D_800EC410.elems[D_800EC410.unkC];
    ((u8 *) p)[3] = 5;
    p->code[0] = 0xE100021B;
    p->code[1] = (idx << 16) | (idx << 8) | idx | 0x66000000;
    p->code[2] = 0x7000A4;
    p->code[4] = 0x200038;
    p->code[3] = (bit << 10) | 0x7CED00A0;
    p->tag = (p->tag & 0xFF000000) | (e->unk4 & 0x00FFFFFF);
    e->unk4 = (e->unk4 & 0xFF000000) | ((u32) p & 0x00FFFFFF);
    D_800EC410.unk4 = p + 1;
}
