// game.c: the dance game object: create and destroy, init, the per-frame update with its demo and play phases, the
// level-up check, picking a pattern, cueing and scoring a step, the pom-pom direction distance, the step check and
// the debug overlay, 0x80105014-0x801065F4, Banana_GameCreate .. Banana_GameDrawDebug in address order. The end of one
// of the developers' original files, recovered from the link layout. MINI3's code is C++ built by a compiler that
// writes a file's string literals and const data first, then the vtables of the classes whose key function the file
// defines, then the functions, each jump table after its function (GCC 2.7.2's cc1plus and PsyQ 4.1's CC1PSX, tested
// on this machine), so inside one object no literal follows a vtable or a jump table and no vtable follows a jump
// table. This file's rodata: Banana_GameDrawDebug's format strings (D_801000DC_elapsedFmt .. D_80100164_sumFmt), then
// the game vtable D_80100174_gameVtable (its key function is Banana_GameDestroy, the class's only virtual function;
// Banana_GameCreate stores it), then Banana_GamePlay's jump table jtbl_80100184. The last function's strings lying
// before the second function's vtable make Banana_GameDestroy .. Banana_GameDrawDebug one object, and
// Banana_GameCreate shares the vtable. The end is proven: the next rodata item, the caption vtable
// D_80100198_captionVtable, follows that jump table, so it starts another object (caption.c), whose constructor
// Banana_CaptionCreate_801065F4 is the next function. Where the file begins is not proven: these strings follow the
// jump table of Banana_DancerArmInput_80103064 (jtbl_801000C8), so another object ends somewhere after that function,
// at one of the 14 function starts from Banana_DancerBounce_80103E5C to Banana_GameCreate, and MINI3's linker leaves
// no padding to show which; those functions keep their own files. The file name is ours, from the Banana_Game prefix;
// no string names it. Banana_GamePlay keeps its own inlined copy of the level-up check (check_level_up), written for
// its codegen. It builds in five parts, because no single setting of this build reproduces the whole file (all of it
// under PsyQ 4.1 -O2 -G8, the closest to the original compiler, does not rebuild: Banana_GamePlay changes size):
// Banana_GameDestroy, Banana_GamePickPattern, Banana_GameScoreStep, Banana_GameArmDirDistance and Banana_GameCheckStep
// use PsyQ 4.1 -O2 -G8, Banana_GameCheckLevelUp and Banana_GamePlay PsyQ 4.1 -O2 -G0, all with maspsx; the others GCC
// 2.8.1 -O2 -G0 with maspsx (the noreorder-epilogue variant; Banana_GameCueStep with sink-restores too), except
// Banana_GameResetPhase with GNU as (tools/compiler_assignments.json).
#include "ctx.h"

// The three level thresholds (D_80118CDC_levelThresholds).
typedef struct LevelThresholds {
    s16 v[3];
} LevelThresholds;

// One step of a dance pattern, 8 bytes.
typedef struct DanceStep {
    u8 len;                             // step length in 24-frame units
    u8 move;                            // step's foot/jump move for Banana_DancerSetMove_80104234; nonzero: Banana_GameScoreStep_80105DC0 wants the move done
    struct {
        u8 dst;                         // pom-pom target direction (Banana_DancerSetArms_80104390 dst; Banana_GameCheckStep_80106090 compares the arm input's direction)
        u8 mode;                        // pom-pom move mode (Banana_DancerSetArms_80104390 mode; how Banana_GameScoreStep_80105DC0 scores it)
        u8 dur;                         // pom-pom move duration (Banana_DancerSetArms_80104390 dur)
    } arm[2];
} DanceStep;

// An arm of a dance step as Banana_GameArmDirDistance_80105FE8 reads it: the target direction as a signed byte.
typedef struct ArmDirArmView {
    u8 unk0;
    u8 unk1;
    s8 target;                          // pom-pom target direction (step byte 2 / 5)
} ArmDirArmView;

// A dance step as Banana_GameArmDirDistance_80105FE8 reads it.
typedef struct ArmDirStepView {
    ArmDirArmView t[2];
    u8 pad[2];
} ArmDirStepView;

// The pad state the game reads.
typedef struct PadInfo {
    u8 pad[0x64];
    u16 held;                           // port 1 buttons down, PAD_* bits
} PadInfo;

// A dancer's C++ vtable entry the destructor calls through.
typedef struct DancerVtable {
    u8 pad0[8];
    s16 delta;
    s16 pad;
    void (*fn)(void *, s32);
} DancerVtable;

// An arm-input entry of a dancer (the player's: Banana_DancerControl_80102C50).
typedef struct DancerArmInput {
    u8 v0;                              // move kind Banana_GameCheckStep_80106090 matches against the step's mode
    u8 v1;
    u8 v2;                              // direction (Banana_GameArmDirDistance_80105FE8, Banana_GameCheckStep_80106090)
    u8 pad[8];
} DancerArmInput;

// A dancer object (Banana_DancerCreate_801022EC), 0x250 bytes.
typedef struct DancerObj {
    u8 pad0[0x22C];
    DancerArmInput ent[2];              // 0x22C the arm-input blocks
    u8 pad242[6];
    u8 move;                            // 0x248 the dancer's foot/jump move
    u8 pad249[3];
    DancerVtable *vt;
} DancerObj;

// The current dance pattern: the steps, or as Banana_GameArmDirDistance_80105FE8 reads them.
typedef union {
    DanceStep *steps;
    ArmDirStepView *armDir;
} DancePattern;

// The game object's fields from +0x8000 (the code reaches them through that address).
typedef struct GameHi {
    u8 pad0[0x5D4];                     // the end of the caption object
    u8 state;                           // 0 demo, 1 play (Banana_GameUpdate_8010527C also has an empty case 2)
    s8 beatTimer;                       // frames left in the 0x30-frame beat; the demo reloads it to 0x30 below 0 (a new random move every 49 frames)
    u8 debugOn;                         // debug overlay shown
    u8 pad5D7;
    s16 elapsed;                        // "ELAPSED" in the debug overlay (Banana_GameDrawDebug_80106298)
    union { s16 s; u16 u; } loop;       // "LOOP" in the debug overlay (printed + 1); Banana_GameCheckLevelUp_80105504 counts it as a u16
    u8 stepIndex;                       // current step of the pattern
    u8 span;                            // "SPAN" in the debug overlay
    s8 timing;                          // "TIMING" in the debug overlay
    u8 subState;                        // play phase (Banana_GamePlay_8010572C): 0/1 pick a pattern, 2 dancers 0 and 1 step through it, 3 set up the pad turn, 4 pad turn scored by Banana_GameScoreStep_80105DC0
    u8 moveDone;                        // 1 once the player did the step's foot/jump move
    u8 matchDone[2];                    // per pom-pom, 1 once match reached 7 (all checks passed)
    u8 match[2];                        // left / right pom-pom check bits (Banana_GameCheckStep_80106090): & 4 = "MOVE" OK, & 1 = "POS" OK
    u8 pad5E5;
    s16 sum;                            // "SUM" in the debug overlay
    s16 pointLast;                      // "POINT LAST" in the debug overlay
    u8 level;                           // "LEVEL" in the debug overlay (printed + 1)
    s8 phase;                           // "PHASE" in the debug overlay (printed as 5 - phase)
    DancePattern pattern;               // current dance pattern (array of 8-byte steps)
    u8 *vtable;                         // C++ vtable pointer (D_80100174_gameVtable)
} GameHi;

// The game object (Banana_GameCreate_80105014). Field names in GameHi are the labels of the debug overlay's own
// format strings (MINI3.EXE D_801000DC_elapsedFmt...D_80100164_sumFmt).
typedef struct GameObj {
    u8 pad0[0x234];                     // the background object (Banana_Bg*)
    DancerObj dancers[3];               // Banana_DancerCreate_801022EC, 0x250 bytes each; Banana_GamePlay_8010572C drives 0 and 1 from the
                                        // pattern, and dancer 2, the player's, from the pad via Banana_DancerControl_80102C50
    u8 pad924[0x596C - 0x924];          // the debug text object (Banana_DebugText*)
    u8 caption[0x8000 - 0x596C];        // the start of the caption bar object (Banana_Caption*)
    GameHi hi;
} GameObj;

extern LevelThresholds D_80118CDC_levelThresholds;
extern u8 D_80100174_gameVtable[];
extern char D_801000DC_elapsedFmt[];
extern char D_801000E8_loopFmt[];
extern char D_801000F4_levelFmt[];
extern char D_80100100_phaseFmt[];
extern char D_8010010C_spanFmt[];
extern char D_80100118_timingFmt[];
extern char D_80100124_leftMoveFmt[];
extern char D_80100134_posFmt[];
extern char D_80100140_rightMoveFmt[];
extern char D_80100150_pointLastFmt[];
extern char D_80100164_sumFmt[];
extern char D_80118CE4_okStr[];
extern char D_80118CE8_ngStr[];
extern u8 D_80116388_levelPatterns[][10];
extern DanceStep D_80115E68_patternSet0[][8];
extern DanceStep D_80115FA8_patternSet1[][8];
extern DanceStep D_801160E8_patternSet2[][8];
extern DanceStep D_80116228_patternSet3[][8];
extern u8 D_80116358_captionText[];
extern s8 D_801163B0_posePenalty[];
extern s8 D_801163BC_turnPenalty[];

extern void Banana_BgCreate_80101E34(void *);
extern void Banana_DancerCreate_801022EC(DancerObj *);
extern void Banana_DebugTextCreate_8010709C(void *);
extern void Banana_CaptionCreate_801065F4(void *);
extern void Banana_DancerSetArms_80104390(void *, u8, u8, u8, u8, u8, u8);
extern void Banana_DancerReset_801026C0(void *);
extern s32 rand(void);
extern void Banana_DancerSetMove_80104234(void *, u8);
extern void Banana_DancerStepBounce_80102750(DancerObj *);
extern void Banana_DancerAnimate_801042A8(void *);
extern void Banana_DancerDraw_80102BCC(void *, s32);
extern void Banana_BgDraw_80102268(void *, s32);
extern void Banana_CaptionDestroy_80106610(void *, s32);
extern void Banana_DebugTextDestroy_801070B0(void *, s32);
extern void Banana_DancerDestroy_80102300(DancerObj *, s32);
extern void Banana_BgDestroy_80101E48(void *, s32);
extern void __builtin_delete(GameObj *);
extern void sprintf(char *, char *, ...);
extern void Banana_DebugTextPrint_80107338(void *, s32, s32, s32, char *, s32);
extern void Banana_BgInit_80101E7C(void *);
extern void Banana_DancerInit_80102334(void *, s32, s32);
extern void Banana_DebugTextInit_801070E4(void *, s32, s32, s32, s32);
extern void Banana_CaptionInit_80106648(void *, s32, s32, s32, s32);
extern void Banana_CaptionSetText_801069D8(void *, u8 *);
extern void Banana_DancerControl_80102C50(void *, PadInfo *);
extern void Banana_DancerClearArmStates_8010269C(void *);
extern void Banana_DancerSetBounce_8010278C(void *, u8);
extern void Banana_CaptionUpdate_80106BC8(void *);
extern void Banana_CaptionSetMode_80106BA0(void *, s32);
extern void Banana_DebugTextDraw_8010754C(void *, s32);
extern void Banana_CaptionDraw_80106CC8(void *, s32);

void Banana_GameResetPhase_80105268(GameObj *o);
void Banana_GameDemo_80105378(GameObj *o, PadInfo *pad, s32 disp);
void Banana_GamePlay_8010572C(GameObj *obj, PadInfo *pad, s32 disp);
s32 Banana_GameCueStep_80105CDC(GameObj *o);
void Banana_GameScoreStep_80105DC0(GameObj *o);
u8 Banana_GameArmDirDistance_80105FE8(GameObj *o, s32 i, s32 dir);
void Banana_GameCheckStep_80106090(GameObj *o);
void Banana_GameDrawDebug_80106298(GameObj *o, s32 disp);

// ---- Create, destroy and init --------------------------------------------

GameObj *Banana_GameCreate_80105014(GameObj *obj) {
    DancerObj *p;
    s32 i;
    obj->hi.vtable = D_80100174_gameVtable;
    Banana_BgCreate_80101E34(obj);
    p = obj->dancers;

    for (i = 1; i != -1; i--) {
        Banana_DancerCreate_801022EC(p);
        p++;
    }

    Banana_DancerCreate_801022EC(&obj->dancers[2]);
    Banana_DebugTextCreate_8010709C(obj->pad924);
    Banana_CaptionCreate_801065F4(obj->caption);
    return obj;
}

void Banana_GameDestroy_801050A4(GameObj *obj, s32 flags) {
    DancerObj *p;
    DancerObj *base;

    obj->hi.vtable = D_80100174_gameVtable;
    Banana_CaptionDestroy_80106610(obj->caption, 2);
    Banana_DebugTextDestroy_801070B0(obj->pad924, 2);
    Banana_DancerDestroy_80102300(&obj->dancers[2], 2);
    base = obj->dancers;
    if (base != 0) {
        p = base + 2;
        if (base != p) {
            DancerObj *b = base;
            do {
                p--;
                p->vt->fn((u8 *)p + p->vt->delta, 2);
            } while (b != p);
        }
    }

    Banana_BgDestroy_80101E48(obj, 2);

    if (flags & 1) {
        __builtin_delete(obj);
    }
}

void Banana_GameInit_80105184(GameObj *obj) {
    GameHi *h = &obj->hi;
    h->debugOn = 1;
    h->elapsed = 0;
    h->loop.s = 0;
    h->beatTimer = 0;
    h->span = 0;
    h->stepIndex = 0;
    h->span = 0;
    h->sum = 0;
    h->pointLast = 0;
    h->pattern.steps = 0;
    h->level = 0;
    Banana_GameResetPhase_80105268(obj);
    Banana_BgInit_80101E7C(obj);
    Banana_DancerInit_80102334(&obj->dancers[0], 0x14, 0x54);
    Banana_DancerInit_80102334(&obj->dancers[1], 0xF0, 0x54);
    Banana_DancerInit_80102334(&obj->dancers[2], 0x84, 0x5E);
    Banana_DebugTextInit_801070E4(obj->pad924, 0x280, 0, 0x300, 0x1F0);
    Banana_CaptionInit_80106648(obj->caption, 0xA, 0xD2, 0x2C0, 0);
    h->state = 1;
    h->subState = 0;
}

void Banana_GameResetPhase_80105268(GameObj *o) {
    o->hi.phase = 4;
}

// ---- The update: demo and play -------------------------------------------

void Banana_GameUpdate_8010527C(GameObj *o, PadInfo *pad, s32 disp) {
    switch (o->hi.state) {
    case 0:
        Banana_GameDemo_80105378(o, pad, disp);
        break;
    case 1:
        Banana_GamePlay_8010572C(o, pad, disp);
        break;
    case 2:
        break;
    }
}

void func_801052D4(GameObj *o) {
    Banana_DancerSetMove_80104234(&o->dancers[0], rand() % 4);
    Banana_DancerSetMove_80104234(&o->dancers[1], rand() % 4);
    Banana_DancerSetMove_80104234(&o->dancers[2], rand() % 4);
}

void Banana_GameDemo_80105378(GameObj *o, PadInfo *pad, s32 disp) {
    if (pad->held & 0x800) {
        o->hi.state = 1;
        o->hi.subState = 0;
        Banana_DancerReset_801026C0(&o->dancers[0]);
        Banana_DancerReset_801026C0(&o->dancers[1]);
        Banana_DancerReset_801026C0(&o->dancers[2]);
    }

    if (--o->hi.beatTimer < 0) {
        o->hi.beatTimer = 0x30;
        Banana_DancerSetMove_80104234(&o->dancers[0], rand() % 4);
        Banana_DancerSetMove_80104234(&o->dancers[1], rand() % 4);
        Banana_DancerSetMove_80104234(&o->dancers[2], rand() % 4);
    }

    Banana_DancerStepBounce_80102750(&o->dancers[0]);
    Banana_DancerAnimate_801042A8(&o->dancers[0]);
    Banana_DancerAnimate_801042A8(&o->dancers[1]);
    Banana_DancerAnimate_801042A8(&o->dancers[2]);
    Banana_DancerDraw_80102BCC(&o->dancers[0], disp);
    Banana_DancerDraw_80102BCC(&o->dancers[1], disp);
    Banana_DancerDraw_80102BCC(&o->dancers[2], disp);
    Banana_BgDraw_80102268(o, disp);
}

void Banana_GameCheckLevelUp_80105504(GameObj *o) {
    GameHi *h = &o->hi;
    LevelThresholds t = D_80118CDC_levelThresholds;
    s16 (*v)[3] = &t.v;

    if (h->level >= 3) { h->loop.u++; h->level = 0; h->sum = 0; }
    else if ((*v)[h->level] < h->sum) { h->level++; }
}

void Banana_GamePickPattern_80105590(GameObj *o) {
    s32 r;
    s32 k;
    GameHi *h;

    r = rand() % 10;
    h = &o->hi;
    switch ((D_80116388_levelPatterns[h->level])[r]) {
    case 0:
        r = rand();
        k = r % 4;
        h->pattern.steps = D_80115E68_patternSet0[k];
        break;
    case 1:
        r = rand();
        k = r % 4;
        h->pattern.steps = D_80115FA8_patternSet1[k];
        break;
    case 2:
        r = rand();
        k = r % 4;
        h->pattern.steps = D_801160E8_patternSet2[k];
        break;
    case 3:
        k = rand() % 3;
        h->pattern.steps = D_80116228_patternSet3[k];
        break;
    }
}

// Banana_GameCheckLevelUp_80105504 as Banana_GamePlay inlines it.
static inline void check_level_up(GameObj *o) {
    LevelThresholds t;
    GameHi *h;
    t = D_80118CDC_levelThresholds;
    h = &o->hi;
    if (h->level >= 3) {
        h->loop.s++;
        h->level = 0;
        h->sum = 0;
    } else if (t.v[h->level] < h->sum) {
        h->level++;
    }
}

#define H (&obj->hi)

void Banana_GamePlay_8010572C(GameObj *obj, PadInfo *pad, s32 disp) {

    if (pad->held & 0x100) {
        H->state = 0;
        Banana_DancerReset_801026C0(&obj->dancers[0]);
        Banana_DancerReset_801026C0(&obj->dancers[1]);
        Banana_DancerReset_801026C0(&obj->dancers[2]);
    }

    if (pad->held & 0x10) {
        H->debugOn = H->debugOn == 0;
    }

    switch (H->subState) {
    case 0:
    case 1:
        if (--H->phase <= 0) {
            check_level_up(obj);
            H->phase = 4;
        }

        Banana_GamePickPattern_80105590(obj);
        Banana_CaptionSetText_801069D8(obj->caption, D_80116358_captionText);
        H->stepIndex = 0;
        H->span = 0;
        H->beatTimer = 0x30;
        H->timing = Banana_GameCueStep_80105CDC(obj);
        {
        s32 k = H->pattern.steps[H->stepIndex].move;
        Banana_DancerSetMove_80104234(&obj->dancers[0], k);
        Banana_DancerSetMove_80104234(&obj->dancers[1], k);
        }

        Banana_DancerAnimate_801042A8(&obj->dancers[0]);
        Banana_DancerAnimate_801042A8(&obj->dancers[1]);
        Banana_DancerControl_80102C50(&obj->dancers[2], pad);
        H->subState = 2;
        H->elapsed++;
        break;
    case 2:
        if (--H->beatTimer <= 0) {
            H->beatTimer = 0x30;
        }

        if (--H->timing <= 0) {
            H->span += H->pattern.steps[H->stepIndex].len;
            if (H->span >= 8) {
                Banana_DancerSetMove_80104234(&obj->dancers[0], 0);
                Banana_DancerSetMove_80104234(&obj->dancers[1], 0);
                Banana_DancerClearArmStates_8010269C(&obj->dancers[2]);
                H->subState = 3;
            } else {
                H->stepIndex++;
                H->timing = Banana_GameCueStep_80105CDC(obj);
                {
                s32 k2 = H->pattern.steps[H->stepIndex].move;
                Banana_DancerSetMove_80104234(&obj->dancers[0], k2);
                Banana_DancerSetMove_80104234(&obj->dancers[1], k2);
                }
            }
        }

        Banana_DancerSetBounce_8010278C(&obj->dancers[0], 0x30 - H->beatTimer);
        Banana_DancerAnimate_801042A8(&obj->dancers[0]);
        Banana_DancerAnimate_801042A8(&obj->dancers[1]);
        Banana_DancerControl_80102C50(&obj->dancers[2], pad);
        Banana_CaptionUpdate_80106BC8(obj->caption);
        break;
    case 3:
        Banana_CaptionSetMode_80106BA0(obj->caption, 1);
        H->stepIndex = 0;
        H->beatTimer = 0x30;
        H->match[1] = 0;
        H->match[0] = 0;
        H->matchDone[1] = 0;
        H->matchDone[0] = 0;
        H->moveDone = 0;
        H->span = 0;
        H->timing = H->pattern.steps[H->stepIndex].len * 24;
        H->subState = 4;
        Banana_DancerAnimate_801042A8(&obj->dancers[0]);
        Banana_DancerAnimate_801042A8(&obj->dancers[1]);
        Banana_DancerControl_80102C50(&obj->dancers[2], pad);
        break;
    case 4:
        if (--H->beatTimer <= 0) {
            H->beatTimer = 0x30;
        }

        if (--H->timing <= 0) {
            Banana_GameScoreStep_80105DC0(obj);
            H->match[1] = 0;
            H->match[0] = 0;
            H->matchDone[1] = 0;
            H->matchDone[0] = 0;
            H->moveDone = 0;
            H->sum += H->pointLast;
            H->span += H->pattern.steps[H->stepIndex].len;
            if (H->span >= 8) {
                Banana_DancerClearArmStates_8010269C(&obj->dancers[2]);
                H->subState = 1;
            } else {
                H->stepIndex++;
                H->timing = H->pattern.steps[H->stepIndex].len * 24;
            }
        }

        Banana_DancerSetBounce_8010278C(&obj->dancers[0], 0x30 - H->beatTimer);
        Banana_DancerAnimate_801042A8(&obj->dancers[0]);
        Banana_DancerAnimate_801042A8(&obj->dancers[1]);
        Banana_DancerControl_80102C50(&obj->dancers[2], pad);
        Banana_CaptionUpdate_80106BC8(obj->caption);
        Banana_GameCheckStep_80106090(obj);
        break;
    }

    if (H->debugOn) {
        Banana_GameDrawDebug_80106298(obj, disp);
    }

    Banana_DancerDraw_80102BCC(&obj->dancers[0], disp);
    Banana_DancerDraw_80102BCC(&obj->dancers[1], disp);
    Banana_DancerDraw_80102BCC(&obj->dancers[2], disp);

    if (H->debugOn) {
        Banana_DebugTextDraw_8010754C(obj->pad924, disp);
    }

    Banana_CaptionDraw_80106CC8(obj->caption, disp);
    Banana_BgDraw_80102268(obj, disp);
}

// ---- Steps: cue, score and check -----------------------------------------

s32 Banana_GameCueStep_80105CDC(GameObj *o) {
    s32 i;

    for (i = 0; i < 2; i++) {
        Banana_DancerSetArms_80104390(&o->dancers[i],
                      o->hi.pattern.steps[o->hi.stepIndex].arm[0].dst, o->hi.pattern.steps[o->hi.stepIndex].arm[0].mode, o->hi.pattern.steps[o->hi.stepIndex].arm[0].dur,
                      o->hi.pattern.steps[o->hi.stepIndex].arm[1].dst, o->hi.pattern.steps[o->hi.stepIndex].arm[1].mode, o->hi.pattern.steps[o->hi.stepIndex].arm[1].dur);
    }

    return o->hi.pattern.steps[o->hi.stepIndex].len * 24;
}

void Banana_GameScoreStep_80105DC0(GameObj *o) {
    s32 i;

    o->hi.pointLast = 100;

    if (o->hi.pattern.steps[o->hi.stepIndex].move != 0 && o->hi.moveDone == 0) {
        o->hi.pointLast = 80;
    }

    for (i = 0; i < 2; i++) {
        if (o->hi.matchDone[i] != 0) {
            continue;
        }

        switch (o->hi.pattern.steps[o->hi.stepIndex].arm[i].mode) {
        case 0:
            if (o->hi.match[i] & 3) {
                break;
            }

            // goto penalty / c3: cases share the penalty tails; copying them into each case changes the code; needed for the byte match
            goto penalty;
        case 1:
            if (!(o->hi.match[i] & 4) || o->hi.pattern.steps[o->hi.stepIndex].arm[i].dst == 0) {
                goto penalty;
            }

            o->hi.pointLast -= D_801163B0_posePenalty[Banana_GameArmDirDistance_80105FE8(o, i, 1)];
            break;
        case 2:
            if (!(o->hi.match[i] & 4)) {
                goto penalty;
            }

            o->hi.pointLast -= D_801163BC_turnPenalty[Banana_GameArmDirDistance_80105FE8(o, i, -1)];
            break;
        case 3:
            if (o->hi.match[i] & 4) {
                goto c3;
            }

        penalty:
            o->hi.pointLast -= 50;
            break;
        c3:
            o->hi.pointLast -= D_801163BC_turnPenalty[Banana_GameArmDirDistance_80105FE8(o, i, 1)];
            break;
        }
    }

    if (o->hi.pointLast < 0) {
        o->hi.pointLast = 0;
    }
}

u8 Banana_GameArmDirDistance_80105FE8(GameObj *o, s32 i, s32 dir) {
    u8 n = 0;
    s8 target = o->hi.pattern.armDir[o->hi.stepIndex].t[i].target;
    s8 cur = o->dancers[2].ent[i].v2;

    while (cur != target) {
        cur += dir;
        n++;

        if (dir < 0) {
            if (cur <= 0) cur = 8;
        } else {
            if (cur >= 9) cur = 1;
        }

        if (n >= 8) break;
    }

    return n;
}

void Banana_GameCheckStep_80106090(GameObj *o) {
    s32 i;
    DancerArmInput *e;
    DancerArmInput *e2;
    DancerObj *s;
    u8 y = o->hi.pattern.steps[o->hi.stepIndex].move;

    if (o->hi.moveDone == 0) {
        switch (o->dancers[2].move) {
        case 1:
            if (y == 1) {
                o->hi.moveDone = 1;
            }
            break;
        case 2:
            if (y == o->dancers[2].move) {
                o->hi.moveDone = 1;
            }
            break;
        case 3:
            if (y == o->dancers[2].move) {
                o->hi.moveDone = 1;
            }
            break;
        }
    }

    for (i = 0; ({ s32 t = i; t < 2; }); i++) {
        if (o->hi.matchDone[i] == 1) {
            continue;
        }

        o->hi.match[i] = 0;
        s = &o->dancers[2];
        e = &s->ent[i];
        e2 = e;

        if (e->v2 == o->hi.pattern.steps[o->hi.stepIndex].arm[i].dst) {
            o->hi.match[i] = 1;
        }

        if (e->v1 == 1) {
            o->hi.match[i] |= 2;
        }

        switch (e2->v0) {
        case 1:
            break;
        case 2:
            if (o->hi.pattern.steps[o->hi.stepIndex].arm[i].mode == 2) {
                o->hi.match[i] |= 4;
            }
            break;
        case 3:
            if (o->hi.pattern.steps[o->hi.stepIndex].arm[i].mode == 3) {
                o->hi.match[i] |= 4;
            }
            break;
        case 4:
            if (o->hi.pattern.steps[o->hi.stepIndex].arm[i].mode == 1) {
                o->hi.match[i] |= 4;
            }
            break;
        }

        if (o->hi.match[i] == 7) {
            o->hi.matchDone[i] = 1;
        }
    }
}

// ---- Debug overlay -------------------------------------------------------

void Banana_GameDrawDebug_80106298(GameObj *o, s32 disp) {
    char buf[32];

    sprintf(buf, D_801000DC_elapsedFmt, o->hi.elapsed);
    Banana_DebugTextPrint_80107338(o->pad924, disp, 8, 2, buf, 0);
    sprintf(buf, D_801000E8_loopFmt, o->hi.loop.s + 1);
    Banana_DebugTextPrint_80107338(o->pad924, disp, 11, 3, buf, 0);
    sprintf(buf, D_801000F4_levelFmt, o->hi.level + 1);
    Banana_DebugTextPrint_80107338(o->pad924, disp, 10, 4, buf, 0);
    sprintf(buf, D_80100100_phaseFmt, 5 - o->hi.phase);
    Banana_DebugTextPrint_80107338(o->pad924, disp, 10, 5, buf, 0);
    sprintf(buf, D_8010010C_spanFmt, o->hi.span);
    Banana_DebugTextPrint_80107338(o->pad924, disp, 11, 6, buf, 0);
    sprintf(buf, D_80100118_timingFmt, o->hi.timing);
    Banana_DebugTextPrint_80107338(o->pad924, disp, 9, 7, buf, 0);
    sprintf(buf, D_80100124_leftMoveFmt, (o->hi.match[0] & 4) ? D_80118CE4_okStr : D_80118CE8_ngStr);
    Banana_DebugTextPrint_80107338(o->pad924, disp, 22, 2, buf, 0);
    sprintf(buf, D_80100134_posFmt, (o->hi.match[0] & 1) ? D_80118CE4_okStr : D_80118CE8_ngStr);
    Banana_DebugTextPrint_80107338(o->pad924, disp, 29, 3, buf, 0);
    sprintf(buf, D_80100140_rightMoveFmt, (o->hi.match[1] & 4) ? D_80118CE4_okStr : D_80118CE8_ngStr);
    Banana_DebugTextPrint_80107338(o->pad924, disp, 22, 4, buf, 0);
    sprintf(buf, D_80100134_posFmt, (o->hi.match[1] & 1) ? D_80118CE4_okStr : D_80118CE8_ngStr);
    Banana_DebugTextPrint_80107338(o->pad924, disp, 29, 5, buf, 0);
    sprintf(buf, D_80100150_pointLastFmt, o->hi.pointLast);
    Banana_DebugTextPrint_80107338(o->pad924, disp, 22, 7, buf, 0);
    sprintf(buf, D_80100164_sumFmt, o->hi.sum);
    Banana_DebugTextPrint_80107338(o->pad924, disp, 29, 8, buf, 0);
}
