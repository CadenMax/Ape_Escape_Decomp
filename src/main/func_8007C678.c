#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec8b;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 unk6;
    Vec8b unk8;
    s32 unk10;
} Struct800F5290;

typedef struct {
    u8 pad0[0x80];
    Vec8b unk80;
} Struct800EC2A0;

typedef struct {
    u8 pad0[0x1F4];
    s32 unk1F4;
    s32 unk1F8;
    s32 unk1FC;
    u8 pad200[0x14];
    s32 unk214;
    s32 unk218;
    s32 unk21C;
} Struct800F47F0;

extern Struct800F5290 D_800F5290;
extern Struct800EC2A0 D_800EC2A0_player;
extern Struct800F47F0 D_800F47F0;

extern void Sound_PlaySE_800878D0(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32, Struct800F5290 *);

void func_8007C678(void) {
    s32 shift = 1;

    D_800F5290.unk8 = D_800EC2A0_player.unk80;
    D_800F5290.unk10 = shift;
    D_800F5290.unk6 = 0x200;
    D_800F5290.x = (D_800F47F0.unk1F4 + D_800F47F0.unk214) >> shift;
    D_800F5290.y = (D_800F47F0.unk1F8 + D_800F47F0.unk218) >> shift;
    D_800F5290.z = (D_800F47F0.unk1FC + D_800F47F0.unk21C) >> shift;
    Pad_Vibrate_8001418C(shift, 0xFF, 6, &D_800F5290);
    Sound_PlaySE_800878D0(0x28);
}
