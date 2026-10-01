#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 r0, g0, b0;
    u8 r1, g1, b1;
} ColorSet;

typedef struct {
    u8 pad0[0x5D4];
    u8 unk5D4;
    s8 unk5D5;
    u8 unk5D6;
    u8 pad5D7;
    s16 unk5D8;
    s16 unk5DA;
    u8 unk5DC;
    u8 unk5DD;
    s8 unk5DE;
    u8 unk5DF;
    u8 unk5E0;
    u8 unk5E1;
    u8 unk5E2;
    u8 unk5E3;
    u8 unk5E4;
    u8 pad5E5;
    s16 unk5E6;
    s16 unk5E8;
    u8 unk5EA;
    s8 unk5EB;
    ColorSet *unk5EC;
} Hi;

typedef struct {
    s16 v[3];
} Tbl3;

typedef struct {
    u8 pad[0x64];
    u16 unk64;
} Pad;

extern Tbl3 D_80118CDC_levelThresholds;
extern u8 D_80116358_captionText[];
extern void Banana_DancerReset_801026C0(u8 *);
extern void Banana_GamePickPattern_80105590(u8 *);
extern void Banana_CaptionSetText_801069D8(u8 *, u8 *);
extern s32 Banana_GameCueStep_80105CDC(u8 *);
extern void Banana_DancerSetMove_80104234(u8 *, s32);
extern void Banana_DancerAnimate_801042A8(u8 *);
extern void Banana_DancerControl_80102C50(u8 *, Pad *);
extern void Banana_DancerClearArmStates_8010269C(u8 *);
extern void Banana_DancerSetBounce_8010278C(u8 *, u8);
extern void Banana_CaptionUpdate_80106BC8(u8 *);
extern void Banana_CaptionSetMode_80106BA0(u8 *, s32);
extern void Banana_GameScoreStep_80105DC0(u8 *);
extern void Banana_GameCheckStep_80106090(u8 *);
extern void Banana_GameDrawDebug_80106298(u8 *, s32);
extern void Banana_DancerDraw_80102BCC(u8 *, s32);
extern void Banana_DebugTextDraw_8010754C(u8 *, s32);
extern void Banana_CaptionDraw_80106CC8(u8 *, s32);
extern void Banana_BgDraw_80102268(u8 *, s32);

static inline void Banana_GameCheckLevelUp_80105504(u8 *o) {
    Tbl3 t;
    Hi *h;
    t = D_80118CDC_levelThresholds;
    h = (Hi *)(o + 0x8000);
    if (h->unk5EA >= 3) {
        h->unk5DA++;
        h->unk5EA = 0;
        h->unk5E6 = 0;
    } else if (t.v[h->unk5EA] < h->unk5E6) {
        h->unk5EA++;
    }
}

#define H ((Hi *)(obj + 0x8000))

void Banana_GamePlay_8010572C(u8 *obj, Pad *pad, s32 arg2) {

    if (pad->unk64 & 0x100) {
        H->unk5D4 = 0;
        Banana_DancerReset_801026C0(obj + 0x234);
        Banana_DancerReset_801026C0(obj + 0x484);
        Banana_DancerReset_801026C0(obj + 0x6D4);
    }
    if (pad->unk64 & 0x10) {
        H->unk5D6 = H->unk5D6 == 0;
    }
    switch (H->unk5DF) {
    case 0:
    case 1:
        if (--H->unk5EB <= 0) {
            Banana_GameCheckLevelUp_80105504(obj);
            H->unk5EB = 4;
        }
        Banana_GamePickPattern_80105590(obj);
        Banana_CaptionSetText_801069D8(obj + 0x596C, D_80116358_captionText);
        H->unk5DC = 0;
        H->unk5DD = 0;
        H->unk5D5 = 0x30;
        H->unk5DE = Banana_GameCueStep_80105CDC(obj);
        {
        s32 k = H->unk5EC[H->unk5DC].unk1;
        Banana_DancerSetMove_80104234(obj + 0x234, k);
        Banana_DancerSetMove_80104234(obj + 0x484, k);
        }
        Banana_DancerAnimate_801042A8(obj + 0x234);
        Banana_DancerAnimate_801042A8(obj + 0x484);
        Banana_DancerControl_80102C50(obj + 0x6D4, pad);
        H->unk5DF = 2;
        H->unk5D8++;
        break;
    case 2:
        if (--H->unk5D5 <= 0) {
            H->unk5D5 = 0x30;
        }
        if (--H->unk5DE <= 0) {
            H->unk5DD += H->unk5EC[H->unk5DC].unk0;
            if (H->unk5DD >= 8) {
                Banana_DancerSetMove_80104234(obj + 0x234, 0);
                Banana_DancerSetMove_80104234(obj + 0x484, 0);
                Banana_DancerClearArmStates_8010269C(obj + 0x6D4);
                H->unk5DF = 3;
            } else {
                H->unk5DC++;
                H->unk5DE = Banana_GameCueStep_80105CDC(obj);
                {
                s32 k2 = H->unk5EC[H->unk5DC].unk1;
                Banana_DancerSetMove_80104234(obj + 0x234, k2);
                Banana_DancerSetMove_80104234(obj + 0x484, k2);
                }
            }
        }
        Banana_DancerSetBounce_8010278C(obj + 0x234, 0x30 - H->unk5D5);
        Banana_DancerAnimate_801042A8(obj + 0x234);
        Banana_DancerAnimate_801042A8(obj + 0x484);
        Banana_DancerControl_80102C50(obj + 0x6D4, pad);
        Banana_CaptionUpdate_80106BC8(obj + 0x596C);
        break;
    case 3:
        Banana_CaptionSetMode_80106BA0(obj + 0x596C, 1);
        H->unk5DC = 0;
        H->unk5D5 = 0x30;
        H->unk5E4 = 0;
        H->unk5E3 = 0;
        H->unk5E2 = 0;
        H->unk5E1 = 0;
        H->unk5E0 = 0;
        H->unk5DD = 0;
        H->unk5DE = H->unk5EC[H->unk5DC].unk0 * 24;
        H->unk5DF = 4;
        Banana_DancerAnimate_801042A8(obj + 0x234);
        Banana_DancerAnimate_801042A8(obj + 0x484);
        Banana_DancerControl_80102C50(obj + 0x6D4, pad);
        break;
    case 4:
        if (--H->unk5D5 <= 0) {
            H->unk5D5 = 0x30;
        }
        if (--H->unk5DE <= 0) {
            Banana_GameScoreStep_80105DC0(obj);
            H->unk5E4 = 0;
            H->unk5E3 = 0;
            H->unk5E2 = 0;
            H->unk5E1 = 0;
            H->unk5E0 = 0;
            H->unk5E6 += H->unk5E8;
            H->unk5DD += H->unk5EC[H->unk5DC].unk0;
            if (H->unk5DD >= 8) {
                Banana_DancerClearArmStates_8010269C(obj + 0x6D4);
                H->unk5DF = 1;
            } else {
                H->unk5DC++;
                H->unk5DE = H->unk5EC[H->unk5DC].unk0 * 24;
            }
        }
        Banana_DancerSetBounce_8010278C(obj + 0x234, 0x30 - H->unk5D5);
        Banana_DancerAnimate_801042A8(obj + 0x234);
        Banana_DancerAnimate_801042A8(obj + 0x484);
        Banana_DancerControl_80102C50(obj + 0x6D4, pad);
        Banana_CaptionUpdate_80106BC8(obj + 0x596C);
        Banana_GameCheckStep_80106090(obj);
        break;
    }
    if (H->unk5D6) {
        Banana_GameDrawDebug_80106298(obj, arg2);
    }
    Banana_DancerDraw_80102BCC(obj + 0x234, arg2);
    Banana_DancerDraw_80102BCC(obj + 0x484, arg2);
    Banana_DancerDraw_80102BCC(obj + 0x6D4, arg2);
    if (H->unk5D6) {
        Banana_DebugTextDraw_8010754C(obj + 0x924, arg2);
    }
    Banana_CaptionDraw_80106CC8(obj + 0x596C, arg2);
    Banana_BgDraw_80102268(obj, arg2);
}
