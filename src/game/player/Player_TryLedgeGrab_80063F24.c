#include "ctx.h"
#include "player.h"
#include "game.h"

typedef struct {
    s16 source;                         // 0x00 -1 none, 0 grid node, 1 room object
    s16 index;                          // 0x02 index of the room object or grid node
    u16 shape;                          // 0x04 shape word
    u16 kind;                           // 0x06 RoomObj.kind, 0 for a node
    u16 colFlags;                       // 0x08 colFlags
} ScratchB;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
    s32 h;
    s32 unk14;
} Box;

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern s16 D_800EC300_playerDir;
extern s16 D_800EC304_playerDirZ;

extern void VectorNormalSS(SVECTOR *a, SVECTOR *b);
extern s16 Ground_GetHeight_80043420(s32 x, s32 y, s32 z);
extern s16 Ground_HeightAt_800433D0(s32 x, s32 y, s32 z, void *p);
extern s32 Collision_QuerySurface_80078CFC(s32 a, Box *b, SVECTOR *c);
extern void Player_SetState_80064268(s32 arg0);

void Player_TryLedgeGrab_80063F24(void) {
    ScratchB *sp = (ScratchB *)0x1F8003F0;
    SVECTOR dir;
    Box box;
    SVECTOR hit;
    s32 h;
    u16 id;

    if (D_800EC2A0_player.cookies <= 0) {
        return;
    }

    if ((D_800EC2A0_player.contact >> 28) == 8) {
        return;
    }

    switch (D_800EC410_game.playerMode) {
    case 1:
    case 3:
    case 5:
    case 6:
        return;
    }

    dir.vy = 0;

    if (D_800EC300_playerDir > 0x800) {
        dir.vx = 1;
    } else if (D_800EC300_playerDir < -0x800) {
        dir.vx = -1;
    } else {
        dir.vx = 0;
    }

    if (D_800EC304_playerDirZ > 0x800) {
        dir.vz = 1;
    } else if (D_800EC304_playerDirZ < -0x800) {
        dir.vz = -1;
    } else {
        dir.vz = 0;
    }

    VectorNormalSS(&dir, &dir);

    if (D_800EC2A0_player.moveY <= 0) {
        return;
    }

    if (D_800EC2A0_player.posY >= (s16)Ground_GetHeight_80043420(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ)) {
        return;
    }

    if ((D_800EC2A0_player.stateFlags & 0xF0) == 0xC0) {
        return;
    }

    D_800EC410_game.queryMode = 1;
    h = Ground_HeightAt_800433D0(D_800EC2A0_player.posX + dir.vx / 32, D_800EC2A0_player.posY - 0x100,
                      D_800EC2A0_player.posZ + dir.vz / 32, &D_800EC2A0_player.slopeX);
    box.x = D_800EC2A0_player.posX + dir.vx / 32;
    box.y = D_800EC2A0_player.posY - 0x100;
    box.z = D_800EC2A0_player.posZ + dir.vz / 32;
    box.w = D_800EC2A0_player.radius;
    box.h = D_800EC2A0_player.height;
    if (D_800EC2A0_player.posY - h < 0x81 || D_800EC2A0_player.posY - h >= 0x100) {
        return;
    }

    if (*(s32 *)&D_800EC2A0_player.slopeX != 0) {
        return;
    }

    if (sp->source < 0) {
        return;
    }

    if (sp->colFlags & 0x4000) {
        return;
    }

    id = sp->shape & 0xFF;
    if (id == 0x24) {
        return;
    }

    if (id == 0x25) {
        return;
    }

    if (id == 0x53) {
        return;
    }

    if (id == 0x54) {
        return;
    }

    if ((sp->kind & 0xFF) == 0xA) {
        return;
    }

    if (Collision_QuerySurface_80078CFC(0, &box, &hit) >= 0) {
        return;
    }

    D_800EC2A0_player.posX += dir.vx / 32;
    D_800EC2A0_player.posZ += dir.vz / 32;
    D_800EC2A0_player.posY = h;
    D_800EC2A0_player.moveX = 0;
    D_800EC2A0_player.moveY = 0;
    D_800EC2A0_player.moveZ = 0;
    Player_SetState_80064268(0xE);
    D_800EC2A0_player.dir = dir;
}
