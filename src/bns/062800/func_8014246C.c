#include "ctx.h"
#include "player.h"

typedef struct Entity {
    char unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    char unk2E[0x60 - 0x2E];
    SVECTOR unk60;
} Entity;

extern Player D_800EC2A0_player;
extern void func_80030200(SVECTOR *a, SVECTOR *b);

void func_8014246C(Entity *arg0) {
    arg0->unk60.vx = D_800EC2A0_player.posX - arg0->unk24;
    arg0->unk60.vy = D_800EC2A0_player.posY - arg0->unk28;
    arg0->unk60.vz = D_800EC2A0_player.posZ - arg0->unk2C;
    func_80030200(&arg0->unk60, &arg0->unk60);
}
