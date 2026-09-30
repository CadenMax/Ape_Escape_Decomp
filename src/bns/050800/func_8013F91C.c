#include "ctx.h"
#include "player.h"

typedef struct Foo {
    u8 pad[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Foo;

extern Player D_800EC2A0_player;
extern s32 D_800EC2C4;

s32 func_8013F91C(Foo *arg0, s32 arg1) {
    s32 var_a3;
    s32 t;

    var_a3 = 0;
    if ((D_800EC2C4 - arg0->unk24) >= 0 ? (D_800EC2C4 - arg0->unk24) < arg1 : (arg0->unk24 - D_800EC2C4) < arg1) {
        t = D_800EC2A0_player.posY - arg0->unk28 + 0xD7;
        if (t < 0) {
            t = -t;
        }
        if (t < arg1) {
            if ((D_800EC2A0_player.posZ - arg0->unk2C) >= 0 ? (D_800EC2A0_player.posZ - arg0->unk2C) < arg1 : (arg0->unk2C - D_800EC2A0_player.posZ) < arg1) {
                var_a3 = 1;
            }
        }
    }
    return var_a3;
}
