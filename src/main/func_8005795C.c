#include "ctx.h"

typedef struct {
    u8 unk0[0x9A];
    u16 unk9A;
    u16 unk9C;
    u16 unk9E;
    u16 unkA0;
    u16 unkA2;
    u16 unkA4;
    s16 unkA6;
    u8 unkA8[0xE4 - 0xA8];
} UnkE6A20;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} UnkE7860;

typedef struct {
    u8 unk0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} UnkEC2A0;

extern UnkE6A20 D_800E6A20_zako[];
extern UnkE7860 D_800E7860;
extern u16 D_800AE9D0;
extern UnkEC2A0 D_800EC2A0_player;

extern s32 func_80056E9C(s32, s32, s32);
extern void func_800576A8(s32, s32, s32);

void func_8005795C(void) {
    u16 x;
    u16 z;

    x = D_800E6A20_zako[D_800E7860.unk2].unk9A;
    z = D_800E6A20_zako[D_800E7860.unk2].unk9E;
    if (D_800E7860.unk1 < 3) {
        D_800AE9D0 = D_800AE9D0 * 5 + 1;
        if (((D_800AE9D0 >> 8) & 0xF) == 0) {
            if (func_80056E9C(D_800EC2A0_player.unk24 - (s16) x, D_800EC2A0_player.unk2C - (s16) z, D_800E6A20_zako[D_800E7860.unk2].unkA6) != 0) {
                func_800576A8(0x23, (s16) x, (s16) z);
            }
        }
    }
}
