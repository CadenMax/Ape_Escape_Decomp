#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
} ScratchB;

typedef struct {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    char pad3C[0x8];
    s16 unk44;
    s16 unk46;
    char pad48[0x8];
    u32 unk50;
    char pad54[0xC];
    SVECTOR unk60;
    char pad68[0x8];
    s32 unk70;
    char pad74[0x74];
    s16 unkE8;
    char padEA[0x1A];
    s32 unk104;
} Struct800EC2A0;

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

extern Struct800EC2A0 D_800EC2A0_player;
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

    if (D_800EC2A0_player.unkE8 <= 0) {
        return;
    }
    if ((D_800EC2A0_player.unk50 >> 28) == 8) {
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

    if (D_800EC2A0_player.unk34 <= 0) {
        return;
    }
    if (D_800EC2A0_player.unk28 >= (s16)func_80043420(D_800EC2A0_player.unk24, D_800EC2A0_player.unk28, D_800EC2A0_player.unk2C)) {
        return;
    }
    if ((D_800EC2A0_player.unk70 & 0xF0) == 0xC0) {
        return;
    }
    D_800EC410.unk829E = 1;
    h = Ground_HeightAt_800433D0(D_800EC2A0_player.unk24 + dir.vx / 32, D_800EC2A0_player.unk28 - 0x100,
                      D_800EC2A0_player.unk2C + dir.vz / 32, &D_800EC2A0_player.unk104);
    box.x = D_800EC2A0_player.unk24 + dir.vx / 32;
    box.y = D_800EC2A0_player.unk28 - 0x100;
    box.z = D_800EC2A0_player.unk2C + dir.vz / 32;
    box.w = D_800EC2A0_player.unk44;
    box.h = D_800EC2A0_player.unk46;
    if (D_800EC2A0_player.unk28 - h < 0x81 || D_800EC2A0_player.unk28 - h >= 0x100) {
        return;
    }
    if (D_800EC2A0_player.unk104 != 0) {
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
    D_800EC2A0_player.unk24 += dir.vx / 32;
    D_800EC2A0_player.unk2C += dir.vz / 32;
    D_800EC2A0_player.unk28 = h;
    D_800EC2A0_player.unk30 = 0;
    D_800EC2A0_player.unk34 = 0;
    D_800EC2A0_player.unk38 = 0;
    Player_SetState_80064268(0xE);
    D_800EC2A0_player.unk60 = dir;
}
