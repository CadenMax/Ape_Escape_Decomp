#include "ctx.h"

typedef struct UnkStruct80142BE0 {
    u8 unk0[8];
    s16 x0;                             // SPRT x0
    s16 y0;                             // SPRT y0
    s8 u0;                              // SPRT u0
    s8 v0;                              // SPRT v0
    s16 clut;                           // SPRT clut
    s16 w;                              // SPRT w
    s16 h;                              // SPRT h
} UnkStruct80142BE0;

typedef struct UnkStruct80142BC8 {
    u8 unk0[0xC];
} UnkStruct80142BC8;

extern UnkStruct80142BE0 D_80142BE0_titleSprites[];
extern UnkStruct80142BC8 D_80142BC8_titleDrawModes[];

extern void func_80128098(UnkStruct80142BE0 *);
extern void func_80127FD8(UnkStruct80142BE0 *, s32);
extern void func_80128008(UnkStruct80142BE0 *, s32);
extern void func_80128148(UnkStruct80142BC8 *, s32, s32, s32, s32);

void Ski_InitTitleSprite_80104B64(void) {
    s16 i;
    UnkStruct80142BE0 *p;

    for (i = 0; i < 2; i++) {
        p = &D_80142BE0_titleSprites[i];
        func_80128098(p);
        func_80127FD8(p, 0);
        func_80128008(p, 1);
        p->clut = 0x7A58;
        p->x0 = 0xC;
        p->y0 = 0xB0;
        p->v0 = 0x40;
        p->w = 0x80;
        p->u0 = 0;
        p->h = 0x44;
        func_80128148(&D_80142BC8_titleDrawModes[i], 0, 0, 0x99, 0);
    }
}
