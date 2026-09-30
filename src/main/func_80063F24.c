#include "ctx.h"
#include "player.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
} ScratchB;

typedef struct {
    s32 unk0;
    char pad4[0x8154];
    u16 unk8158;
    char pad815A[0x144];
    s16 unk829E;
} Struct800EC410;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
    s32 h;
    s32 unk14;
} Box;

extern Player D_800EC2A0_player;
extern Struct800EC410 D_800EC410;
extern s16 D_800EC300;
extern s16 D_800EC304;

extern void func_80030200(SVECTOR *a, SVECTOR *b);
extern s16 func_80043420(s32 x, s32 y, s32 z);
extern s16 Ground_HeightAt_800433D0(s32 x, s32 y, s32 z, void *p);
extern s32 func_80078CFC(s32 a, Box *b, SVECTOR *c);
extern void Player_SetState_80064268(s32 arg0);

void func_80063F24(void) {
    ScratchB *sp = (ScratchB *)0x1F8003F0;
    SVECTOR dir;
    Box box;
    SVECTOR sp30;
    s32 h;
    u16 id;

    if (D_800EC2A0_player.cookies <= 0) {
        return;
    }
    if ((D_800EC2A0_player.contact >> 28) == 8) {
        return;
    }
    switch (D_800EC410.unk8158) {
    case 1:
    case 3:
    case 5:
    case 6:
        return;
    }

    dir.vy = 0;
    if (D_800EC300 > 0x800) {
        dir.vx = 1;
    } else if (D_800EC300 < -0x800) {
        dir.vx = -1;
    } else {
        dir.vx = 0;
    }
    if (D_800EC304 > 0x800) {
        dir.vz = 1;
    } else if (D_800EC304 < -0x800) {
        dir.vz = -1;
    } else {
        dir.vz = 0;
    }
    func_80030200(&dir, &dir);

    if (D_800EC2A0_player.moveY <= 0) {
        return;
    }
    if (D_800EC2A0_player.posY >= (s16)func_80043420(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ)) {
        return;
    }
    if ((D_800EC2A0_player.stateFlags & 0xF0) == 0xC0) {
        return;
    }
    D_800EC410.unk829E = 1;
    h = Ground_HeightAt_800433D0(D_800EC2A0_player.posX + dir.vx / 32, D_800EC2A0_player.posY - 0x100,
                      D_800EC2A0_player.posZ + dir.vz / 32, &D_800EC2A0_player.unk104);
    box.x = D_800EC2A0_player.posX + dir.vx / 32;
    box.y = D_800EC2A0_player.posY - 0x100;
    box.z = D_800EC2A0_player.posZ + dir.vz / 32;
    box.w = D_800EC2A0_player.unk44;
    box.h = D_800EC2A0_player.height;
    if (D_800EC2A0_player.posY - h < 0x81 || D_800EC2A0_player.posY - h >= 0x100) {
        return;
    }
    if (*(s32 *)&D_800EC2A0_player.unk104 != 0) {
        return;
    }
    if (sp->unk0 < 0) {
        return;
    }
    if (sp->unk8 & 0x4000) {
        return;
    }
    id = sp->unk4 & 0xFF;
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
    if ((sp->unk6 & 0xFF) == 0xA) {
        return;
    }
    if (func_80078CFC(0, &box, &sp30) >= 0) {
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
