#include "ctx.h"

typedef struct Obj {
    /* 0x000 */ s8 pad0[0x24];
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ s32 unk2C;
    /* 0x030 */ s8 pad30[0x50 - 0x30];
    /* 0x050 */ u32 unk50;
    /* 0x054 */ s8 pad54[0x5C - 0x54];
    /* 0x05C */ s16 unk5C;
    /* 0x05E */ s8 pad5E[2];
    /* 0x060 */ s16 unk60;
    /* 0x062 */ s8 pad62[2];
    /* 0x064 */ s16 unk64;
    /* 0x066 */ s8 pad66[0x7F - 0x66];
    /* 0x07F */ s8 unk7F;
    /* 0x080 */ s8 unk80;
    /* 0x081 */ s8 pad81[0x88 - 0x81];
    /* 0x088 */ u16 *unk88;
    /* 0x08C */ s8 pad8C[0x96 - 0x8C];
    /* 0x096 */ s16 unk96;
    /* 0x098 */ s8 pad98[0xA8 - 0x98];
    /* 0x0A8 */ s16 unkA8;
    /* 0x0AA */ s16 unkAA;
    /* 0x0AC */ s16 unkAC;
    /* 0x0AE */ s16 unkAE;
    /* 0x0B0 */ s8 padB0[0xE0 - 0xB0];
    /* 0x0E0 */ s32 unkE0;
} Obj;

typedef struct Player {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Player;

extern Player D_800EC2A0_player;

extern s32 Math_AngleXZ_80046360(s32 x, s32 y);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void func_8013D000(Obj *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Obj *, s32);
extern void Sound_PlaySE_800878D0(s32);

s32 func_8013D100(Obj *o) {
    if ((o->unk50 >> 28) != 0xB) {
        return 0;
    }
    o->unk80 = 6;
    o->unk7F = 6;
    o->unk5C = o->unk88[0xC];
    o->unk96 = -0x78;
    o->unkE0 &= ~0x10000;
    o->unkA8 = 0xF0;
    o->unkAA = Math_AngleXZ_80046360(o->unk24 - D_800EC2A0_player.unk24, o->unk2C - D_800EC2A0_player.unk2C) % 0x1000;
    o->unkAC = (o->unkAA + 0x800) % 0x1000;
    o->unk60 = func_8002FC40(o->unkAC);
    o->unk64 = func_8002FB70(o->unkAC);
    o->unkAE = 0;
    func_8013D000(o, 0, -200, 0);
    Obj_PlaySE_80055424(o, 0xB4);
    Sound_PlaySE_800878D0(0x5F);
    Sound_PlaySE_800878D0(0x15);
    return 1;
}
