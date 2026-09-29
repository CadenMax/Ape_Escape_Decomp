#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u16 unk6;
} Unk800E7860;

typedef struct {
    u8 pad0[0x12];
    u8 unk12;
} Unk800E7890;

typedef struct {
    u8 pad0[0x86];
    s16 unk86;
    u8 pad88[0x12];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    u8 padA0[4];
    u16 unkA4;
    u16 unkA6;
    u8 padA8[0x38];
    s32 unkE0;
} Unk800E6A20;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Unk800EC2A0;

extern Unk800E7860 D_800E7860;
extern Unk800E7890 D_800E7890_zakoCtl;
extern Unk800E6A20 D_800E6A20_zako[];
extern Unk800EC2A0 D_800EC2A0_player;
extern u16 D_800AE9D0;
extern u16 D_800AE9D2;

extern s32 func_80043420(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_80056BE4(s32 arg0, s32 arg1, s32 arg2);
extern s32 Player_WithinXZ_80057114(s32, s32, s16);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);

void func_80057CD0(void) {
    s32 sp[3];
    Unk800E6A20 *m;
    s16 angle;
    u16 var_s1;
    u16 var_s3;
    u16 var_s4;
    u16 rnd;

    if (D_800E7890_zakoCtl.unk12 == 1) {
        if (D_800E7860.unk4 == 0) {
            rnd = D_800AE9D0 * 5 + 1;
            D_800E7860.unk6 = 0;
            D_800E7860.unk4 = 2;
            D_800AE9D0 = rnd;
            D_800E7860.unk3 = (rnd >> 8) % D_800E7860.unk4;
        }
        D_800E7890_zakoCtl.unk12 = 0;
    }

    if (D_800E7860.unk4 != 0) {
        if (D_800E7860.unk6 == 0) {
            rnd = D_800AE9D0 * 5 + 1;
            D_800AE9D0 = rnd;
            angle = (((rnd >> 8) << 12) / 255) % 4096;
            m = &D_800E6A20_zako[D_800E7860.unk2];
            var_s3 = m->unk9A;
            var_s4 = m->unk9E;
            if (D_800E7860.unk4 != D_800E7860.unk3) {
                rnd = D_800AE9D2 * 5 + 1;
                var_s1 = (rnd >> 8) + 0x320;
                D_800AE9D2 = rnd;
            } else if (Player_WithinXZ_80057114((s16) var_s3, (s16) var_s4, m->unkA6) != 0) {
                var_s1 = m->unkA6;
            } else if (Player_WithinXZ_80057114(m->unk9A, m->unk9E, m->unkA4) != 0) {
                var_s3 = D_800EC2A0_player.unk24;
                var_s4 = D_800EC2A0_player.unk2C;
                rnd = D_800AE9D2 * 5 + 1;
                var_s1 = (rnd >> 8) + 0x64;
                D_800AE9D2 = rnd;
            } else {
                var_s1 = (s16) m->unkA4 / 2;
            }
            sp[0] = (s16) var_s3 + ((func_8002FB70(angle) * (s16) var_s1) >> 12);
            sp[2] = (s16) var_s4 + ((func_8002FC40(angle) * (s16) var_s1) >> 12);
            sp[1] = func_80043420(sp[0], m->unk9C, sp[2]);
            m->unk86 = sp[1];
            m->unkE0 |= 0x100;
            if (func_80056BE4(0x3D, (s32) sp, D_800E7860.unk2) != 0) {
                D_800E7860.unk1++;
            }
            D_800E7860.unk6 = 10;
            D_800E7860.unk4--;
        }
        D_800E7860.unk6--;
    }
}
