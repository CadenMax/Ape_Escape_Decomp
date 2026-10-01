#include "ctx.h"

typedef struct UnkStruct80142BE0 {
    u8 unk0[8];
    s16 unk8;
    s16 unkA;
    s8 unkC;
    s8 unkD;
    s16 unkE;
    s16 unk10;
    s16 unk12;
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
        p->unkE = 0x7A58;
        p->unk8 = 0xC;
        p->unkA = 0xB0;
        p->unkD = 0x40;
        p->unk10 = 0x80;
        p->unkC = 0;
        p->unk12 = 0x44;
        func_80128148(&D_80142BC8_titleDrawModes[i], 0, 0, 0x99, 0);
    }
}
