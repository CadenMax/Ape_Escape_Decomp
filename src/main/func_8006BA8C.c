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
    s32 unk38;
    u8 pad3C[0x70 - 0x3C];
    s32 unk70;
    u8 pad74[0x12C - 0x74];
    s32 unk12C;
    u8 pad130[0x138 - 0x130];
    u16 unk138;
    u16 pad13A;
    s16 unk13C;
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
extern u8 D_800E69C2;
extern s32 D_800EC310;
extern s32 D_800EC410;
extern u16 D_800AE9D0;
extern u16 D_800AE9D2;
extern u16 D_800BAE3C;
extern u8 D_800B1E04[];
extern u8 D_800B4E40[];

extern int abs(int);
extern void func_80079858(s32, s32, s32);
extern void func_800A3820(void *, s32, s32);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Sound_PlaySE_800878D0(s32);
extern void func_8006B9B0(void);
extern void func_8006EF68(void *);
extern void func_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);

void func_8006BA8C(void) {
    UnkStruct1F8003D4 *p = (UnkStruct1F8003D4 *)0x1F8003D4;
    Vec8 sp18;
    Vec8 sp20;
    Vec8 sp28;
    Vec8 sp30;
    s16 temp;
    s32 flag;
    s32 flag2;
    s32 v;
    s32 d;
    s32 n;
    u32 rnd;

    flag = (D_800EC2A0_player.unk138 >> 12) == 1;
    if (flag != D_800BAE38.unk3 && flag != 0) {
        func_80079858(D_800EC2A0_player.unk24, D_800EC2A0_player.unk28, D_800EC2A0_player.unk2C);
        temp = p->unkA - p->unk10;
        D_800BAE38.unk4 = temp;
        D_800B4E50 = temp;
        v = abs(D_800EC2A0_player.unk34);
        if (v >= 0x11) {
            d = D_800EC2A0_player.unk12C - D_800EC2A0_player.unk28;
            if (d < 0x90) {
                if (d < 0x31) {
                    goto end;
                }
                func_800A3820(&sp20, 0, 8);
                sp20.vx = D_800EC2A0_player.unk24;
                sp20.vy = D_800BAE38.unk4;
                sp20.vz = D_800EC2A0_player.unk2C;
                sp18 = sp20;
                Effect_Spawn_80069918(0x101, &sp18);
                Sound_PlaySE_800878D0(0x9D);
                D_800BAE38.unk1 = 0;
            }
        }
    }
end:
    D_800BAE38.unk3 = flag;
    if (D_800E69C2 == 1) {
        return;
    }
    if (D_800BAE38.unk0 != 0) {
        D_800BAE38.unk0--;
        sp18.vx = D_800EC2A0_player.unk24;
        sp18.vy = D_800EC2A0_player.unk28 - 0x80;
        sp18.vz = D_800EC2A0_player.unk2C;
        Effect_Spawn_80069918(0x12, &sp18);
        Effect_Spawn_80069918(0x15, &sp18);
    }
    if (D_800BAE38.unk1 != 0) {
        n = 3;
        if ((D_800EC310 & 0xF0) == 0x40 || D_800BAE38.unk1 < 10) {
            n = 1;
        }
        for (; n > 0; n--) {
            sp20.vx = D_800EC2A0_player.unk24 + (((D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) & 0x7F) - 0x3F;
            sp20.vy = D_800EC2A0_player.unk28 - (((D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) & 0x7F);
            sp20.vz = D_800EC2A0_player.unk2C + (((D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) & 0x7F) - 0x3F;
            Effect_Spawn_80069918(0x11, &sp20);
        }
        D_800BAE38.unk1--;
    }
    if (D_800BAE38.unk3 != 0) {
        flag2 = (D_800EC2A0_player.unk30 != 0) | (D_800EC2A0_player.unk38 != 0);
        if (D_800EC2A0_player.unk28 - 0x100 < D_800EC2A0_player.unk13C && D_800EC2A0_player.unk13C < D_800EC2A0_player.unk28 - 0x40) {
            if ((D_800EC2A0_player.unk70 & 0xF0) == 0x40 && D_800EC2A0_player.unk34 < 0 && D_800BAE38.unk1 == 0 &&
                D_800EC2A0_player.unk28 - D_800EC2A0_player.unk13C < 0xC8) {
                func_8006B9B0();
            }
            if (!(D_800EC410 & 1)) {
                func_800A3820(&sp30, 0, 8);
                sp30.vx = D_800EC2A0_player.unk24;
                sp30.vy = D_800EC2A0_player.unk13C;
                sp30.vz = D_800EC2A0_player.unk2C;
                sp28 = sp30;
                func_8006EF68(&sp28);
                rnd = D_800AE9D0 * 5 + 1;
                D_800AE9D0 = rnd;
                if (((rnd >> 8) & 3) == 0) {
                    func_800702E4(&sp28, D_800B1E04, 1, 0, 0);
                }
                if (flag2 || D_800BAE38.unk0) {
                    Effect_Spawn_80069918(0x14, D_800B4E40);
                }
            }
        }
        if (D_800EC2A0_player.unk28 - 0x80 < D_800EC2A0_player.unk13C) {
            rnd = D_800AE9D2 * 5 + 1;
            D_800AE9D2 = rnd;
            if (((rnd >> 8) & 0x1F) == 0) {
                sp28.vx = D_800EC2A0_player.unk24;
                sp28.vy = D_800BAE3C;
                sp28.vz = D_800EC2A0_player.unk2C;
                func_800702E4(&sp28, D_800B1E04, 1, 0, 0);
            }
        }
        if (D_800EC2A0_player.unk13C < D_800EC2A0_player.unk28 - 0x80) {
            if (flag2 || D_800BAE38.unk0) {
                Effect_Spawn_80069918(0x14, D_800B4E40);
            }
        }
    }
}
