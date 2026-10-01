#include "ctx.h"
#include "player.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} UnkStruct80066EEC;

extern Player D_800EC2A0_player;

void Player_SetSegment_80066EEC(UnkStruct80066EEC *a, UnkStruct80066EEC *b) {
    u16 tmp;

    D_800EC2A0_player.segAX = a->unk0;
    D_800EC2A0_player.segAY = (s16) (a->unk2 + 0x100);
    D_800EC2A0_player.segAZ = a->unk4;
    D_800EC2A0_player.segBX = b->unk0;
    D_800EC2A0_player.segBY = (s16) (b->unk2 + 0x100);
    tmp = b->unk4;
    D_800EC2A0_player.flags |= 4;
    D_800EC2A0_player.segBZ = tmp;
}
