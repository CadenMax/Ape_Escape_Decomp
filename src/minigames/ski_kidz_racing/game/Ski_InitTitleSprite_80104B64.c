#include "ctx.h"
#include "mini2_sprt.h"

typedef struct UnkStruct80142BC8 {
    u8 unk0[0xC];
} UnkStruct80142BC8;

extern Sprt D_80142BE0_titleSprites[];
extern UnkStruct80142BC8 D_80142BC8_titleDrawModes[];

extern void SetSprt(Sprt *);
extern void SetSemiTrans(Sprt *, s32);
extern void SetShadeTex(Sprt *, s32);
extern void SetDrawMode(UnkStruct80142BC8 *, s32, s32, s32, s32);

void Ski_InitTitleSprite_80104B64(void) {
    s16 i;
    Sprt *p;

    for (i = 0; i < 2; i++) {
        p = &D_80142BE0_titleSprites[i];
        SetSprt(p);
        SetSemiTrans(p, 0);
        SetShadeTex(p, 1);
        p->clut = 0x7A58;
        p->x0 = 0xC;
        p->y0 = 0xB0;
        p->v0 = 0x40;
        p->w = 0x80;
        p->u0 = 0;
        p->h = 0x44;
        SetDrawMode(&D_80142BC8_titleDrawModes[i], 0, 0, 0x99, 0);
    }
}
