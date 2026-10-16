#include "ctx.h"
#include "player.h"

typedef struct {
    u16 vx;                             // 0x00 segment end x
    u16 vy;                             // 0x02 segment end y
    u16 vz;                             // 0x04 segment end z
} UnkStruct80066EEC;

extern Player D_800EC2A0_player;

void Player_SetSegment_80066EEC(UnkStruct80066EEC *a, UnkStruct80066EEC *b) {
    u16 tmp;

    D_800EC2A0_player.segAX = a->vx;
    D_800EC2A0_player.segAY = (s16) (a->vy + 0x100);
    D_800EC2A0_player.segAZ = a->vz;
    D_800EC2A0_player.segBX = b->vx;
    D_800EC2A0_player.segBY = (s16) (b->vy + 0x100);
    tmp = b->vz;
    D_800EC2A0_player.flags |= 4;
    D_800EC2A0_player.segBZ = tmp;
}
