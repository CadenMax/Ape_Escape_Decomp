#include "ctx.h"

typedef struct UnkArgSub { s32 x; } UnkArgSub;
typedef struct UnkArg80039E70 {
    UnkArgSub *unk0;
    s8 unk4[0xC];
} UnkArg80039E70;
typedef struct UnkEC410Entry {
    s8 unk0[16504];
} UnkEC410Entry;
typedef struct UnkE9D20 {
    s32 unk0[8];
} UnkE9D20;

typedef struct Unk51E0 {
    s8 unk0[4];
    s16 unk4;
    s16 unk6;
    u32 unk8;
} Unk51E0;

typedef struct UnkEC410 {
    s8 unk0[0xC];
    s32 unkC;
    s8 unk10[0x70];
    UnkEC410Entry unk80[1];
} UnkEC410;

extern Unk51E0 D_800F51E0_gadgets;
extern u16 D_800EC2FE_playerState;
extern UnkArg80039E70 D_800EC180;
extern UnkArg80039E70 D_800EC240;
extern UnkE9D20 D_800E9F00;
extern s32 D_800E7DC0;
extern UnkEC410 D_800EC410;

extern void func_800161E0(UnkArg80039E70 *, UnkE9D20 *, s32 *);
extern void Model_Draw_80017CF4(UnkEC410Entry *, s32 *, UnkArg80039E70 *);
extern s32 func_800879B8(s16, s16);
extern void Sound_StopSE_80088144(s32, s16);
extern void func_8006CF50(void);

void func_8009B2A0(void) {
    UnkArg80039E70 *p;
    s16 id;
    s32 v;

    switch (D_800F51E0_gadgets.unk8) {
    case 0:
        v = D_800EC2FE_playerState;
        if (v >= 0x80) {
            if (v < 0x83) {
                id = func_800879B8(0, 0x1D);
                D_800F51E0_gadgets.unk4 = id;
                if (id != -1) {
                    D_800F51E0_gadgets.unk8 = 1;
                }
            } else if (v < 0x85) {
                id = func_800879B8(0, 0x1E);
                D_800F51E0_gadgets.unk6 = id;
                if (id != -1) {
                    D_800F51E0_gadgets.unk8 = 2;
                }
            }
        }
        break;
    case 1:
        v = D_800EC2FE_playerState;
        if (v < 0x83) {
            if (v >= 0x80) {
                break;
            }
        }
        id = D_800F51E0_gadgets.unk4;
        if (id != -1) {
            Sound_StopSE_80088144(0x1D, id);
        }
        D_800F51E0_gadgets.unk8 = 0;
        break;
    case 2:
        v = D_800EC2FE_playerState;
        if (v < 0x85) {
            if (v >= 0x83) {
                break;
            }
        }
        id = D_800F51E0_gadgets.unk6;
        if (id != -1) {
            Sound_StopSE_80088144(0x1E, id);
        }
        D_800F51E0_gadgets.unk8 = 0;
        break;
    }

    v = D_800EC2FE_playerState;
    if (v < 0x85) {
        if (v >= 0x83) {
            p = &D_800EC240;
        } else {
            p = &D_800EC180;
        }
    } else {
        p = &D_800EC180;
    }
    func_800161E0(p, &D_800E9F00, &D_800E7DC0);
    Model_Draw_80017CF4(&D_800EC410.unk80[D_800EC410.unkC], &D_800E7DC0, p);
    if (D_800EC2FE_playerState >= 0x83 && D_800EC2FE_playerState < 0x85) {
        func_8006CF50();
    }
}
