#include "ctx.h"

typedef struct Entry18 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Entry18;

typedef struct Entry38 {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xA];
    s16 unkE;
    u8 pad10[0x16];
    s16 unk26;
    u8 pad28[0x10];
} Entry38;

typedef struct Ctx {
    u8 pad[0x8158];
    u16 unk8158;
    u8 pad815A[0x8214 - 0x815A];
    Entry38 *unk8214;
    s32 unk8218;
    s32 unk821C;
    s32 unk8220;
    s32 unk8224;
    Entry18 *unk8228;
} Ctx;

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10[3];
    s16 unk16;
} Arg;

typedef struct UnkEnt {
    s8 pad0[0x12];
    s16 unk12;
    s8 pad_14[0xC];
} UnkEnt;

typedef struct Cam {
    u8 pad[0x34];
    s32 unk34;
} Cam;

extern Ctx D_800EC410;
extern UnkEnt *D_800B4E24;
extern Cam D_800EC2A0_player;
extern s16 D_800EC2F8;
extern s32 D_80144630;
extern s32 func_800879B8(s32, s32);
extern s32 func_80094B28(s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void func_80094C4C(s32, Entry38 *, s16 *);

s32 func_8013E774(Arg *arg0) {
    Entry18 *e;
    Entry38 *th;

    if (D_800EC410.unk8158 == 8) {
        return 0;
    }
    if (D_800EC410.unk8228[18].unk2 == 1) {
        return 0;
    }
    th = &D_800EC410.unk8214[arg0->unk4];
    e = &D_800EC410.unk8228[arg0->unk16];
    if (e->unk2 == 1) {
        arg0->unk2 = 1;
        if (D_80144630 < 0) {
            D_80144630 = func_800879B8(0, 0xB1);
        }
    } else if (D_800EC2F8 == arg0->unk4 || func_80094B28(arg0->unk8) != 0) {
        arg0->unk2 = 2;
        if (D_80144630 < 0) {
            D_80144630 = func_800879B8(0, 0xB1);
        }
    } else if (arg0->unk2 != 4) {
        arg0->unk2 = 3;
        if (D_80144630 >= 0) {
            Sound_StopSE_80088144(0xB1, D_80144630);
            D_80144630 = -1;
        }
    }
    switch (arg0->unk2) {
    case 0:
        break;
    case 1:
        arg0->unk6 = 0x1E;
        th->unk2 -= arg0->unkC;
        if (th->unk2 < th->unk26) {
            th->unk2 = th->unk26;
            if (D_80144630 >= 0) {
                Sound_StopSE_80088144(0xB1, D_80144630);
                D_80144630 = -1;
            }
        }
        break;
    case 2:
        arg0->unk6 = 0x1E;
        D_800EC2A0_player.unk34 += arg0->unkE;
        th->unk2 += arg0->unkE;
        if (th->unk26 + arg0->unkA < th->unk2) {
            th->unk2 = th->unk26 + arg0->unkA;
            if (D_80144630 >= 0) {
                Sound_StopSE_80088144(0xB1, D_80144630);
                D_80144630 = -1;
            }
        }
        break;
    case 3:
        arg0->unk6--;
        if (arg0->unk6 < 0) {
            arg0->unk2 = 4;
        }
        break;
    case 4:
        th->unk2 -= arg0->unkC / 2;
        if (th->unk2 < th->unk26) {
            th->unk2 = th->unk26;
            if (D_80144630 >= 0) {
                Sound_StopSE_80088144(0xB1, D_80144630);
                D_80144630 = -1;
            }
        }
        break;
    }
    if (arg0->unk2 == 0) {
        return 0;
    }
    if (th->unkE >= 0) {
        D_800B4E24[th->unkE].unk12 = th->unk2;
    }
    if (arg0->unk8 >= 0) {
        func_80094C4C(arg0->unk8, th, arg0->unk10);
    }
    return 0;
}
