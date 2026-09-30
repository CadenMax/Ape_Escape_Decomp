#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad0[0x24];
    u16 unk24;
    u8 pad1[0x6];
    u16 unk2C;
    u8 pad2[0x2E];
    s16 unk5C;
    u8 pad3[0x20];
    u8 unk7E;
    u8 unk7F;
    u8 unk80;
    u8 pad4[0x7];
    struct Unk88 *unk88;
    u8 pad5[0xA];
    u16 unk96;
    u8 pad6[0x10];
    s16 unkA8;
    u8 pad7[0x6];
    s16 unkB0;
    u8 pad8[0x2E];
    s32 unkE0;
} UnkStructArg0;

struct Unk88 {
    u8 pad0[0x4];
    u16 unk4;
};

extern Player D_800EC2A0_player;
extern s8 D_800E78B1;

extern void Obj_TurnToward_8005687C(UnkStructArg0 *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4);
extern s32 func_800564AC(UnkStructArg0 *arg0);

void func_80053174(UnkStructArg0 *arg0) {
    Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - arg0->unk24, D_800EC2A0_player.posZ - arg0->unk2C, 0, 0xB6);
    if (func_800564AC(arg0) != 0) {
        arg0->unkA8 = 0;
        arg0->unkE0 = arg0->unkE0 | 0x10000;
        if (arg0->unk7E == 0x49) {
            arg0->unkB0 = ((D_800E78B1 + 9) << 12) / 360;
        } else {
            arg0->unkB0 = ((D_800E78B1 + 3) << 12) / 360;
        }
        arg0->unk80 = 3;
        arg0->unk7F = 1;
        arg0->unk5C = arg0->unk88->unk4;
    }
    arg0->unk96 += 0xA;
}
