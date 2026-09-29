#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x18];
    s16 unk1E;
    u8 pad20[0x18];
} UnkEntity;

typedef struct {
    u8 pad0[0x812E];
    u16 unk812E;
    u8 pad8130[4];
    u8 unk8134;
    u8 pad8135[0xDF];
    UnkEntity *unk8214;
} UnkEC410;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} UnkEC2A0;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[8];
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Arg91258;

extern UnkEC410 D_800EC410;
extern UnkEC2A0 D_800EC2A0_player;
extern s32 func_80046638(s32 arg0, s32 arg1, s32 arg2);
extern void func_80071814(s32 arg0, s32 arg1);
extern void func_80069944(s32 arg0, s16 arg1, s16 arg2, s16 arg3);

s32 func_80091258(Arg91258 *arg0) {
    UnkEntity *ent;
    s32 angle;
    u8 mode;

    mode = D_800EC410.unk8134;
    if (mode == 0x17 || mode == 7 || mode == 0x15) {
        return 0;
    }

    ent = &D_800EC410.unk8214[arg0->unk4];
    angle = func_80046638(D_800EC2A0_player.unk24 - ent->unk0, D_800EC2A0_player.unk28 - ent->unk2, D_800EC2A0_player.unk2C - ent->unk4);
    switch (arg0->unk2) {
    case 0:
        if (angle < arg0->unkE) {
            func_80071814(arg0->unk14, arg0->unk12);
            if ((u32) (D_800EC410.unk812E - 0x5C) < 7U) {
                arg0->unk2 = 3;
            } else {
                arg0->unk2 = 1;
            }
        }
        break;
    case 1:
        if (angle < arg0->unkE && ent->unk1E >= 0 && arg0->unk10 == 0) {
            func_80071814(arg0->unk14, arg0->unk12);
            func_80069944(0x112, ent->unk0, ent->unk2 - 0xBE, ent->unk4);
        }
        break;
    case 2:
        break;
    case 3:
        if (arg0->unkE < angle) {
            arg0->unk2 = 0;
        } else if (ent->unk1E >= 0) {
            func_80071814(arg0->unk14, arg0->unk12);
            func_80069944(0x112, ent->unk0, ent->unk2 - 0xBE, ent->unk4);
        }
        break;
    }
    return 0;
}
