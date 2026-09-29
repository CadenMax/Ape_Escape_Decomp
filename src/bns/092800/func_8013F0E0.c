#include "ctx.h"

typedef struct Unk80141880 {
    s16 unk0;
    u16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Unk80141880;

typedef struct Unk800EC2A0 {
    s8 pad0[0x2C];
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
} Unk800EC2A0;

extern Unk80141880 D_80141880;
extern Unk800EC2A0 D_800EC2A0_player;
extern u8 D_800B4E48;
extern u8 D_80141640;

extern void Effect_SpawnFrom_8006974C(s32, void *, void *, s32);

void func_8013F0E0(void) {
    s32 x;
    s32 y;

    if (D_80141880.unk2 != 0) {
        x = D_80141880.unk4;
        y = D_80141880.unk8;
        D_80141880.unk2--;
        D_800EC2A0_player.unk30 = x;
        D_800EC2A0_player.unk38 = y;
        if (D_800EC2A0_player.unk2C >= -0xC3F) {
            D_800EC2A0_player.unk2C = -0xC40;
        }
        if (D_800EC2A0_player.unk2C < -0x1FA4) {
            D_800EC2A0_player.unk2C = -0x1FB8;
        }
        D_80141880.unk4 = (x * 7) / 8;
        D_80141880.unk8 = (y * 7) / 8;
        Effect_SpawnFrom_8006974C(0xCE, &D_800B4E48, &D_80141640, 0);
    }
}
