#include "ctx.h"
#include "player.h"

typedef struct Thing {
    u8 pad0[0x24];
    u16 unk24;
    u8 pad26[2];
    u16 unk28;
    u8 pad2A[2];
    u16 unk2C;
    u8 pad2E[0x32];
    SVECTOR unk60;
} Thing;

extern Player D_800EC2A0_player;
extern void func_80030200(SVECTOR *dst, SVECTOR *src);

void func_8013D744(Thing *arg0) {
    SVECTOR *vec;

    arg0->unk60.vx = D_800EC2A0_player.posX - arg0->unk24;
    arg0->unk60.vy = D_800EC2A0_player.posY - arg0->unk28;
    arg0->unk60.vz = D_800EC2A0_player.posZ - arg0->unk2C;
    vec = &arg0->unk60;
    func_80030200(vec, vec);
}
