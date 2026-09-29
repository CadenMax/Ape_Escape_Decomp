#include "ctx.h"

typedef struct Unk88 {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
} Unk88;

typedef struct Entity {
    /* 0x00 */ u8 pad00[0x24];
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u8 pad26[0x2C - 0x26];
    /* 0x2C */ u16 unk2C;
    /* 0x2E */ u8 pad2E[0x5C - 0x2E];
    /* 0x5C */ u16 unk5C;
    /* 0x5E */ u8 pad5E[0x7F - 0x5E];
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ u8 pad80[0x88 - 0x80];
    /* 0x88 */ Unk88 *unk88;
} Entity;

extern u32 D_8014117C;

extern s16 func_80056C78(Entity *, s32, s32, s32);
extern void func_800702E4(void *, void *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);

void func_8013E8FC(Entity *arg0) {
    s16 sp18[3];

    if (arg0->unk7F == 3) {
        if (arg0->unk5C == arg0->unk88[arg0->unk7F].unk0 + 0x1F) {
            sp18[0] = arg0->unk24;
            sp18[1] = func_80056C78(arg0, 0, 0, 0);
            sp18[2] = arg0->unk2C;
            func_800702E4(sp18, &D_8014117C, 1, 0, 0);
            Obj_PlaySE_80055424(arg0, 0x4B);
        }
    }
}
