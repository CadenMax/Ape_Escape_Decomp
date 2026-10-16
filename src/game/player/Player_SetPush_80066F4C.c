#include "ctx.h"

typedef struct {
    s32 xy;                             // 0x00 direction vx and vy as one word
    u16 z;                              // 0x04 direction vz
} Arg0Struct;

typedef struct {
    u8 pad[0xD8];
    s32 pushDirXY;                      // 0xD8 pushDir.vx and .vy as one word
    u16 pushDirZ;                       // 0xDC pushDir.vz
    s16 pushTimer;                      // 0xDE pushDir.pad, the push timer
    u32 flags;                          // 0xE0 Player.flags (|= 8: push)
} Struct1;

extern s32 D_800EC378_playerPushDir;
extern void Player_PushEffect_8006CEFC(s32 a0, s32 a1, s32 a2);

void Player_SetPush_80066F4C(Arg0Struct *dir, s32 timer) {
    u8 *v1;
    Struct1 *s1;
    s32 dirXY;
    s32 dirZ;

    v1 = (u8 *) &D_800EC378_playerPushDir;
    v1 = v1 - 0xD8;
    s1 = (Struct1 *) v1;

    dirXY = dir->xy;
    dirZ = dir->z;
    s1->pushTimer = timer;
    D_800EC378_playerPushDir = dirXY;
    s1->pushDirZ = dirZ;
    s1->flags |= 8;
    Player_PushEffect_8006CEFC(dirZ, timer, dirXY);
}
