#include "ctx.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s16 unk4;
} UnkStruct800BAE38;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
} UnkStruct800EC2A0;

typedef struct {
    u8 pad0[0xA];
    u16 unkA;
    u8 padC[4];
    u16 unk10;
} UnkStruct1F8003D4;

extern UnkStruct800BAE38 D_800BAE38;
extern UnkStruct800EC2A0 D_800EC2A0_player;
extern s16 D_800B4E50;

extern void func_80079858(s32, s32, s32);
extern void func_800A3820(void *, s32, s32);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Sound_PlaySE_800878D0(s32);

void func_8006B8A8(void) {
    UnkStruct1F8003D4 *p = (UnkStruct1F8003D4 *)0x1F8003D4;
    Vec8 sp10;
    Vec8 sp18;
    s16 temp;

    if (D_800BAE38.unk0 == 0) {
        func_80079858(D_800EC2A0_player.unk24, D_800EC2A0_player.unk28, D_800EC2A0_player.unk2C);
        temp = p->unkA - p->unk10;
        D_800BAE38.unk4 = temp;
        D_800B4E50 = temp;
        func_800A3820(&sp18, 0, 8);
        sp18.vx = D_800EC2A0_player.unk24;
        sp18.vy = D_800BAE38.unk4;
        sp18.vz = D_800EC2A0_player.unk2C;
        sp10 = sp18;
        Effect_Spawn_80069918(0x100, &sp10);
        Sound_PlaySE_800878D0(0x72);
        D_800BAE38.unk1 = 0;
        D_800BAE38.unk0 = D_800EC2A0_player.unk34 / 2;
        if (D_800BAE38.unk0 >= 0x15) {
            D_800BAE38.unk0 = 0x14;
        }
    }
}
