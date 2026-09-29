#include "ctx.h"

typedef struct Ctrl {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Ctrl;

typedef struct Obj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad[12];
    s16 unk1E;
    s16 pad2[12];
} Obj;

typedef struct Slot {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    MATRIX *unk1C;
} Slot;

extern u8 D_800EC410[];
extern Slot *D_800B4E24;

extern void Sound_PlaySEAt_80087AF8(s32, Obj *);
extern void Camera_Shake_80048A20(s32);
extern void func_8013D358(s32, s32, s32);
extern void func_80052D0C(s32);
extern s32 func_8002FB70(s32);
extern void func_8002FCE0(SVECTOR *, MATRIX *);

s32 func_8013EFB0(Ctrl *arg0) {
    MATRIX sp10;
    SVECTOR sp30;
    Obj *sp;
    s32 var_s2;
    u8 *base;

    base = D_800EC410;
    var_s2 = 0;
    sp = &(*(Obj **) (base + 0x8214))[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        if (sp->unk1E >= 0) {
            arg0->unk2 = 1;
            arg0->unk6 = arg0->unkA;
            Sound_PlaySEAt_80087AF8(0xAC, sp);
            Camera_Shake_80048A20(0);
            func_8013D358(sp->unk0, sp->unk2, sp->unk4);
            func_80052D0C(1);
        }
        break;
    case 1:
        arg0->unk6 = arg0->unk6 - 1;
        if (arg0->unk6 < 0) {
            arg0->unk2 = 0;
            arg0->unk6 = 0;
        }
        var_s2 = ((-(arg0->unk6 << 9) / arg0->unkA) *
                  func_8002FB70((arg0->unk6 << 13) / arg0->unkA)) / 4096;
        break;
    }
    if (arg0->unkC >= 0) {
        sp30.vy = 0;
        sp30.vz = 0;
        sp30.vx = var_s2;
        func_8002FCE0(&sp30, &sp10);
        *D_800B4E24[arg0->unkC].unk1C = sp10;
    }
    return 0;
}
