#include "ctx.h"

typedef struct {
    u8 len;                             // step length in 24-frame units
    u8 move;                            // step's foot/jump move for Banana_DancerSetMove_80104234
    u8 r0, g0, b0;                      // arm 0 (dst, mode, dur) for Banana_DancerSetArms_80104390
    u8 r1, g1, b1;                      // arm 1 (dst, mode, dur)
} DanceStep;

typedef struct {
    u8 pad0[0x5D4];
    u8 state;                           // 0 demo, 1 play (Banana_GameUpdate_8010527C also has an empty case 2)
    s8 beatTimer;                       // frames left in the 0x30-frame beat
    u8 debugOn;                         // debug overlay shown
    u8 pad5D7;
    s16 elapsed;                        // "ELAPSED" in the debug overlay (Banana_GameDrawDebug_80106298)
    s16 loop;                           // "LOOP" in the debug overlay (Banana_GameDrawDebug_80106298)
    u8 stepIndex;                       // current step of the pattern
    u8 span;                            // "SPAN" in the debug overlay (Banana_GameDrawDebug_80106298)
    s8 timing;                          // "TIMING" in the debug overlay (Banana_GameDrawDebug_80106298)
    u8 subState;                        // play phase (Banana_GamePlay_8010572C): 0/1 pick a pattern, 2 dancers +0x234/+0x484 step through it, 3 set up the pad turn, 4 pad turn scored by Banana_GameScoreStep_80105DC0
    u8 moveDone;                        // 1 once the player did the step's foot/jump move
    u8 matchDone0;                      // pom-pom 0: 1 once match0 reached 7
    u8 matchDone1;                      // pom-pom 1: 1 once match1 reached 7
    u8 match0;                          // "LEFT MOVE / POS" in the debug overlay (Banana_GameDrawDebug_80106298)
    u8 match1;                          // "RIGHT MOVE / POS" in the debug overlay (Banana_GameDrawDebug_80106298)
    u8 pad5E5;
    s16 sum;                            // "SUM" in the debug overlay (Banana_GameDrawDebug_80106298)
    s16 pointLast;                      // "POINT LAST" in the debug overlay (Banana_GameDrawDebug_80106298)
    u8 level;                           // "LEVEL" in the debug overlay (Banana_GameDrawDebug_80106298)
    s8 phase;                           // "PHASE" in the debug overlay (Banana_GameDrawDebug_80106298)
    DanceStep *pattern;                  // current dance pattern (array of 8-byte steps)
} Hi;

typedef struct {
    s16 v[3];
} Tbl3;

typedef struct {
    u8 pad[0x64];
    u16 held;                           // port 1 buttons down, PAD_* bits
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
    if (h->level >= 3) {
        h->loop++;
        h->level = 0;
        h->sum = 0;
    } else if (t.v[h->level] < h->sum) {
        h->level++;
    }
}

#define H ((Hi *)(obj + 0x8000))

void Banana_GamePlay_8010572C(u8 *obj, Pad *pad, s32 disp) {

    if (pad->held & 0x100) {
        H->state = 0;
        Banana_DancerReset_801026C0(obj + 0x234);
        Banana_DancerReset_801026C0(obj + 0x484);
        Banana_DancerReset_801026C0(obj + 0x6D4);
    }

    if (pad->held & 0x10) {
        H->debugOn = H->debugOn == 0;
    }

    switch (H->subState) {
    case 0:
    case 1:
        if (--H->phase <= 0) {
            Banana_GameCheckLevelUp_80105504(obj);
            H->phase = 4;
        }

        Banana_GamePickPattern_80105590(obj);
        Banana_CaptionSetText_801069D8(obj + 0x596C, D_80116358_captionText);
        H->stepIndex = 0;
        H->span = 0;
        H->beatTimer = 0x30;
        H->timing = Banana_GameCueStep_80105CDC(obj);
        {
        s32 k = H->pattern[H->stepIndex].move;
        Banana_DancerSetMove_80104234(obj + 0x234, k);
        Banana_DancerSetMove_80104234(obj + 0x484, k);
        }

        Banana_DancerAnimate_801042A8(obj + 0x234);
        Banana_DancerAnimate_801042A8(obj + 0x484);
        Banana_DancerControl_80102C50(obj + 0x6D4, pad);
        H->subState = 2;
        H->elapsed++;
        break;
    case 2:
        if (--H->beatTimer <= 0) {
            H->beatTimer = 0x30;
        }

        if (--H->timing <= 0) {
            H->span += H->pattern[H->stepIndex].len;
            if (H->span >= 8) {
                Banana_DancerSetMove_80104234(obj + 0x234, 0);
                Banana_DancerSetMove_80104234(obj + 0x484, 0);
                Banana_DancerClearArmStates_8010269C(obj + 0x6D4);
                H->subState = 3;
            } else {
                H->stepIndex++;
                H->timing = Banana_GameCueStep_80105CDC(obj);
                {
                s32 k2 = H->pattern[H->stepIndex].move;
                Banana_DancerSetMove_80104234(obj + 0x234, k2);
                Banana_DancerSetMove_80104234(obj + 0x484, k2);
                }
            }
        }

        Banana_DancerSetBounce_8010278C(obj + 0x234, 0x30 - H->beatTimer);
        Banana_DancerAnimate_801042A8(obj + 0x234);
        Banana_DancerAnimate_801042A8(obj + 0x484);
        Banana_DancerControl_80102C50(obj + 0x6D4, pad);
        Banana_CaptionUpdate_80106BC8(obj + 0x596C);
        break;
    case 3:
        Banana_CaptionSetMode_80106BA0(obj + 0x596C, 1);
        H->stepIndex = 0;
        H->beatTimer = 0x30;
        H->match1 = 0;
        H->match0 = 0;
        H->matchDone1 = 0;
        H->matchDone0 = 0;
        H->moveDone = 0;
        H->span = 0;
        H->timing = H->pattern[H->stepIndex].len * 24;
        H->subState = 4;
        Banana_DancerAnimate_801042A8(obj + 0x234);
        Banana_DancerAnimate_801042A8(obj + 0x484);
        Banana_DancerControl_80102C50(obj + 0x6D4, pad);
        break;
    case 4:
        if (--H->beatTimer <= 0) {
            H->beatTimer = 0x30;
        }

        if (--H->timing <= 0) {
            Banana_GameScoreStep_80105DC0(obj);
            H->match1 = 0;
            H->match0 = 0;
            H->matchDone1 = 0;
            H->matchDone0 = 0;
            H->moveDone = 0;
            H->sum += H->pointLast;
            H->span += H->pattern[H->stepIndex].len;
            if (H->span >= 8) {
                Banana_DancerClearArmStates_8010269C(obj + 0x6D4);
                H->subState = 1;
            } else {
                H->stepIndex++;
                H->timing = H->pattern[H->stepIndex].len * 24;
            }
        }

        Banana_DancerSetBounce_8010278C(obj + 0x234, 0x30 - H->beatTimer);
        Banana_DancerAnimate_801042A8(obj + 0x234);
        Banana_DancerAnimate_801042A8(obj + 0x484);
        Banana_DancerControl_80102C50(obj + 0x6D4, pad);
        Banana_CaptionUpdate_80106BC8(obj + 0x596C);
        Banana_GameCheckStep_80106090(obj);
        break;
    }

    if (H->debugOn) {
        Banana_GameDrawDebug_80106298(obj, disp);
    }

    Banana_DancerDraw_80102BCC(obj + 0x234, disp);
    Banana_DancerDraw_80102BCC(obj + 0x484, disp);
    Banana_DancerDraw_80102BCC(obj + 0x6D4, disp);

    if (H->debugOn) {
        Banana_DebugTextDraw_8010754C(obj + 0x924, disp);
    }

    Banana_CaptionDraw_80106CC8(obj + 0x596C, disp);
    Banana_BgDraw_80102268(obj, disp);
}
