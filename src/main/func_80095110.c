#include "ctx.h"

typedef union {
    u16 u;
    s16 s;
} HalfWord;

typedef struct {
    u8 pad0[0x100];
    HalfWord unk100;
} StructEC2A0;

typedef struct {
    u8 pad0[0x8100];
    s32 unk8100;
    u8 pad8104[0x2A];
    u16 unk812E;
    u16 unk8130;
    u16 unk8132;
    u16 unk8134;
} StructEC410;

extern s16 D_800B38A4;
extern u16 D_800B38A6;
extern StructEC2A0 D_800EC2A0_player;
extern StructEC410 D_800EC410;

extern void func_8007B3D4(s32 arg0);
extern void Sound_PlaySE_800878D0(s32);
extern void func_8005E45C(s32);
extern void Game_Transition_8005D130(s32 a0, s32 a1, s32 a2);
extern void func_80098410(s32);
extern void func_8005DD48(void);
extern s32 func_80097700(void);
extern void func_800956E0(s32, s32);
extern void func_80095324(s32);

s32 func_80095110(void) {
    s32 temp_s0;
    u16 temp_v0;
    s16 val;

    switch (D_800B38A4) {
    case 0:
        temp_v0 = D_800EC2A0_player.unk100.u - 1;
        D_800EC2A0_player.unk100.u = temp_v0;
        if ((s16) temp_v0 <= 0) {
            D_800B38A4 = 3;
        }
        break;
    case 2:
        temp_s0 = D_800EC2A0_player.unk100.s;
        if (temp_s0 > 0) {
            temp_s0--;
            if (temp_s0 == 0) {
                func_8007B3D4(0);
                func_8007B3D4(0xB);
            }
            D_800EC2A0_player.unk100.s = temp_s0;
        }
        /* fallthrough */
    case 1:
        val = (s16) D_800B38A6;
        if (val == 0) {
            Sound_PlaySE_800878D0(7);
            func_80098410(1);
            D_800EC410.unk8100 = 0;
            D_800B38A4 = 3;
        } else if ((s16) (val % 30) == 0) {
            Sound_PlaySE_800878D0(6);
            func_80098410((s16) ((s16) D_800B38A6 / 30) + 1);
        }
        D_800B38A6 = D_800B38A6 - 1;
        break;
    case 3:
        func_8005DD48();
        Game_Transition_8005D130((D_800EC410.unk8134 & 0x6000) | 3, D_800EC410.unk812E, D_800EC410.unk8132);
        func_8007B3D4(0);
        if (func_80097700() != 0) {
            func_800956E0(0, 0);
            func_80095324(0);
            func_8005E45C(0);
        }
        D_800B38A4 = 4;
        break;
    }
    return 0;
}
