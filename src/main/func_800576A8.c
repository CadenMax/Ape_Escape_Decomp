#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
} Struct800E7860;

typedef struct {
    u8 pad0[0xA4];
    s16 unkA4;
    u8 padA6[0xE4 - 0xA6];
} Struct800E6A20;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Struct800EC2A0;

extern Struct800E7860 D_800E7860;
extern Struct800E6A20 D_800E6A20_zako[];
extern Struct800EC2A0 D_800EC2A0_player;
extern u16 D_800AE9D0;
extern u16 D_800AE9D2;

extern s32 func_80056BE4(s32 arg0, s32 *arg1, s32 arg2);
extern s32 func_80056E9C(s32, s32, s32);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);

void func_800576A8(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp[3];
    s16 x;
    s16 z;
    s16 angle;
    s32 dist;

    x = (s16) arg1;
    z = (s16) arg2;

    if (func_80056E9C(D_800EC2A0_player.unk24 - x, D_800EC2A0_player.unk2C - z, D_800E6A20_zako[D_800E7860.unk2].unkA4) != 0) {
        D_800AE9D0 = D_800AE9D0 * 5 + 1;
        angle = (((D_800AE9D0 >> 8) << 12) / 255) % 4096;
        D_800AE9D2 = D_800AE9D2 * 5 + 1;
        dist = (D_800AE9D2 >> 8) + 400;
        sp[0] = D_800EC2A0_player.unk24 + ((func_8002FB70(angle) * dist) >> 12);
        sp[2] = D_800EC2A0_player.unk2C + ((func_8002FC40(angle) * dist) >> 12);
        sp[1] = D_800EC2A0_player.unk28 - 0xFA0;
    } else {
        D_800AE9D0 = D_800AE9D0 * 5 + 1;
        angle = (((D_800AE9D0 >> 8) << 12) / 255) % 4096;
        sp[0] = x + ((func_8002FB70(angle) * D_800E6A20_zako[D_800E7860.unk2].unkA4) >> 12);
        sp[2] = z + ((func_8002FC40(angle) * D_800E6A20_zako[D_800E7860.unk2].unkA4) >> 12);
        sp[1] = D_800EC2A0_player.unk28 - 0xFA0;
    }
    if (func_80056BE4((s16) arg0, sp, D_800E7860.unk2) != 0) {
        D_800E7860.unk1++;
    }
}
