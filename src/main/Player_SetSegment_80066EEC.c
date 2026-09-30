#include "ctx.h"
#include "player.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} UnkStruct80066EEC;

extern Player D_800EC2A0_player;

void Player_SetSegment_80066EEC(UnkStruct80066EEC *arg0, UnkStruct80066EEC *arg1) {
    u16 tmp;

    D_800EC2A0_player.unkC0 = arg0->unk0;
    D_800EC2A0_player.unkC2 = (s16) (arg0->unk2 + 0x100);
    D_800EC2A0_player.unkC4 = arg0->unk4;
    D_800EC2A0_player.unkC6 = arg1->unk0;
    D_800EC2A0_player.unkC8 = (s16) (arg1->unk2 + 0x100);
    tmp = arg1->unk4;
    D_800EC2A0_player.flags |= 4;
    D_800EC2A0_player.unkCA = tmp;
}
