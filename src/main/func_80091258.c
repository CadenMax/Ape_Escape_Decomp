#include "ctx.h"
#include "player.h"
#include "game.h"

typedef struct RoomObj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x18];
    s16 unk1E;
    u8 pad20[0x18];
} UnkEntity;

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

extern Game D_800EC410;
extern Player D_800EC2A0_player;
extern s32 func_80046638(s32 arg0, s32 arg1, s32 arg2);
extern void func_80071814(s32 arg0, s32 arg1);
extern void func_80069944(s32 arg0, s16 arg1, s16 arg2, s16 arg3);

s32 func_80091258(Arg91258 *arg0) {
    UnkEntity *ent;
    s32 angle;
    u8 mode;

    mode = D_800EC410.exitReason.b;
    if (mode == 0x17 || mode == 7 || mode == 0x15) {
        return 0;
    }

    ent = &D_800EC410.roomObjs[arg0->unk4];
    angle = func_80046638(D_800EC2A0_player.posX - ent->unk0, D_800EC2A0_player.posY - ent->unk2, D_800EC2A0_player.posZ - ent->unk4);
    switch (arg0->unk2) {
    case 0:
        if (angle < arg0->unkE) {
            func_80071814(arg0->unk14, arg0->unk12);
            if ((u32) (D_800EC410.room - 0x5C) < 7U) {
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
