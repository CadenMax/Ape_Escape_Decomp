#include "ctx.h"
#include "player.h"

typedef struct Entity {
    u8 unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 unk2E[0x32];
    SVECTOR unk60;
} Entity;

extern Player D_800EC2A0_player;
extern void func_80030200(SVECTOR *a, SVECTOR *b);

void func_80140694(Entity *arg0) {
    SVECTOR *sp;

    arg0->unk60.vx = D_800EC2A0_player.posX - arg0->unk24;
    arg0->unk60.vy = D_800EC2A0_player.posY - arg0->unk28;
    arg0->unk60.vz = D_800EC2A0_player.posZ - arg0->unk2C;
    sp = &arg0->unk60;
    func_80030200(sp, sp);
}
