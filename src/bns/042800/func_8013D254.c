#include "ctx.h"
#include "player.h"

typedef struct Thing {
    u8 pad[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2[0x60 - 0x2E];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} Thing;

extern Player D_800EC2A0_player;
extern void func_80030200(s16 *a, s16 *b);

void func_8013D254(Thing *arg0) {
    s16 *temp;

    arg0->unk60 = D_800EC2A0_player.posX - arg0->unk24;
    arg0->unk62 = D_800EC2A0_player.posY - arg0->unk28;
    arg0->unk64 = D_800EC2A0_player.posZ - arg0->unk2C;
    temp = &arg0->unk60;
    func_80030200(temp, temp);
}
