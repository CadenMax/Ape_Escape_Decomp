#include "ctx.h"

typedef struct Unk8013E560 {
    u8 pad00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2E[0x60 - 0x2E];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x7C - 0x66];
    s8 unk7C;
    u8 pad7D[0xA8 - 0x7D];
    s16 unkA8;
} Unk8013E560;

typedef struct Pos8013E560 {
    s16 x;
    s16 y;
    s16 z;
} Pos8013E560;

typedef struct Blk8013E560 {
    u8 pad00[0x812E];
    u16 unk812E;
} Blk8013E560;

extern u8 D_800EC410[];
extern u8 D_801426C0[];

extern s32 func_800567D8(void *, s32, s32, s32);
extern s32 Effect_SpawnFrom_8006974C(s32, void *, void *, s32);
extern s32 func_8008850C(s32, s32, void *);

void func_8013E560(Unk8013E560 *arg0) {
    Pos8013E560 pos;
    Blk8013E560 *blk;
    s32 vx;
    s32 vz;

    if ((arg0->unkA8 != 0) || (func_800567D8(arg0, 0x5A, 0xB50, 0x400) != 0)) {
        vx = arg0->unk60;
        vz = arg0->unk64;
        pos.x = arg0->unk24 + ((vx * 15) >> 10);
        pos.y = arg0->unk28 - 0x2C6;
        pos.z = arg0->unk2C + ((vz * 15) >> 10);
        blk = (Blk8013E560 *)D_800EC410;
        if (blk->unk812E == 9) {
            Effect_SpawnFrom_8006974C(0xC9, &pos, D_801426C0, 0);
            Effect_SpawnFrom_8006974C(0xC9, &pos, D_801426C0, 0);
        } else {
            Effect_SpawnFrom_8006974C(0xC8, &pos, D_801426C0, 0);
            Effect_SpawnFrom_8006974C(0xC8, &pos, D_801426C0, 0);
        }
        if (arg0->unk7C == -1) {
            arg0->unk7C = func_8008850C(0x7065, 0x1000, &arg0->unk24);
            arg0->unkA8 = 0x78;
        }
    }
}
