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
    u8 move;                            // step's foot/jump move for Banana_DancerSetMove_80104234
    u8 r0, g0, b0;                      // arm 0 (dst, mode, dur) for Banana_DancerSetArms_80104390
    u8 r1, g1, b1;                      // arm 1 (dst, mode, dur)
} DanceStep;

// A block of 64 bytes of the pattern sets (D_80115E68_patternSet0 ..).
typedef struct PatternBlock {
    u8 d[64];
} PatternBlock;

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

// A dancer object (Banana_DancerCreate_801022EC), 0x250 bytes.
typedef struct DancerObj {
    u8 pad[0x24C];
    DancerVtable *vt;
} DancerObj;

// The game object (Banana_GameCreate_80105014).
typedef struct GameObj {
    u8 pad0[0x234];
    DancerObj dancers[2];               // dancers 0 and 1 (Banana_DancerCreate_801022EC, 0x250 bytes each); Banana_GamePlay_8010572C drives them from the pattern
    DancerObj playerDancer;             // dancer 2 (0x250 bytes); Banana_GamePlay_8010572C drives it from the pad via Banana_DancerControl_80102C50
    u8 pad924[0x596C - 0x924];
    u8 caption[0x85F0 - 0x596C];        // caption bar object (Banana_Caption*)
    u8 *vtable;                         // C++ vtable pointer (D_80100174_gameVtable)
} GameObj;

// The game object as Banana_GameInit_80105184 reads it, from +0x8000.
typedef struct GameInitHi {
    u8 pad0[0x5D4];
    u8 state;                           // 0 demo, 1 play (Banana_GameUpdate_8010527C also has an empty case 2)
    u8 unk5D5;
    u8 debugOn;                         // debug overlay shown
    u8 pad5D7;
    s16 elapsed;                        // "ELAPSED" in the debug overlay (Banana_GameDrawDebug_80106298)
    s16 loop;                           // "LOOP" in the debug overlay (Banana_GameDrawDebug_80106298)
    u8 stepIndex;                       // current step of the pattern
    u8 span;                            // "SPAN" in the debug overlay (Banana_GameDrawDebug_80106298)
    u8 pad5DE;
    u8 subState;                        // play phase (Banana_GamePlay_8010572C): 0/1 pick a pattern, 2 dancers +0x234/+0x484 step through it, 3 set up the pad turn, 4 pad turn scored by Banana_GameScoreStep_80105DC0
    u8 pad5E0[6];
    s16 sum;                            // "SUM" in the debug overlay (Banana_GameDrawDebug_80106298)
    s16 pointLast;                      // "POINT LAST" in the debug overlay (Banana_GameDrawDebug_80106298)
    u8 level;                           // "LEVEL" in the debug overlay (Banana_GameDrawDebug_80106298)
    u8 pad5EB;
    s32 pattern;                        // current dance pattern (array of 8-byte steps)
} GameInitHi;

// The game object as Banana_GameUpdate_8010527C reads it.
typedef struct GameStateObj {
    u8 pad0[0x85D4];
    u8 state;                           // 0 demo, 1 play (Banana_GameUpdate_8010527C also has an empty case 2)
} GameStateObj;

// The game object as Banana_GameDemo_80105378 reads it.
typedef struct GameDemoObj {
    u8 pad0[0x234];
    DancerObj sub[3];
    u8 pad924[0x85D4 - 0x924];
    u8 state;                           // 0 demo, 1 play (Banana_GameUpdate_8010527C also has an empty case 2)
    s8 beatTimer;                       // beat timer; here reloaded to 0x30 when it drops below 0 (a new random move every 49 frames), GamePlay reloads it at 0 (48)
    u8 pad85D6[0x85DA - 0x85D6];
    u16 loop;
    u8 pad85DC[0x85DF - 0x85DC];
    u8 subState;                        // play phase (Banana_GamePlay_8010572C): 0/1 pick a pattern, 2 dancers +0x234/+0x484 step through it, 3 set up the pad turn, 4 pad turn scored by Banana_GameScoreStep_80105DC0
    u8 pad85E0[0x85E6 - 0x85E0];
    s16 sum;
    u8 pad85E8[2];
    u8 level;
} GameDemoObj;

// The game object as Banana_GameCheckLevelUp_80105504 reads it, from +0x8000.
typedef struct GameLevelHi {
    u8 pad0[0x5DA];
    u16 loop;
    u8 pad5DC[0x5E6 - 0x5DC];
    s16 sum;
    u8 pad5E8[2];
    u8 level;                           // "LEVEL" in the debug overlay (Banana_GameDrawDebug_80106298)
} GameLevelHi;

// The game object as Banana_GamePickPattern_80105590 reads it, from +0x8000.
typedef struct GamePickHi {
    u8 pad0[0x5EA];
    u8 level;                           // "LEVEL" in the debug overlay (Banana_GameDrawDebug_80106298)
    u8 pad5EB;
    PatternBlock *pattern;              // current dance pattern (array of 8-byte steps)
} GamePickHi;

// The game object as Banana_GamePickPattern_80105590 reaches it.
typedef struct GamePickObj {
    u8 pad0[0x8000];
    GamePickHi hi;
} GamePickObj;

// The game object as Banana_GamePlay_8010572C reads it, from +0x8000.
typedef struct GamePlayHi {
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
    DanceStep *pattern;                 // current dance pattern (array of 8-byte steps)
} GamePlayHi;

// The game object as Banana_GameCueStep_80105CDC reads it.
typedef struct GameCueObj {
    u8 pad0[0x85DC];
    u8 stepIndex;                       // current step of the pattern
    u8 pad85DD[0x85EC - 0x85DD];
    DanceStep *pattern;                 // current dance pattern (array of 8-byte steps)
} GameCueObj;

// An arm of a dance step as Banana_GameScoreStep_80105DC0 reads it.
typedef struct ScoreArmView {
    u8 tgt;
    u8 mode;
    u8 x;
} ScoreArmView;

// A dance step as Banana_GameScoreStep_80105DC0 reads it.
typedef struct ScoreStepView {
    u8 b0;
    u8 flag;
    ScoreArmView t[2];
} ScoreStepView;

// The game object as Banana_GameScoreStep_80105DC0 reads it.
typedef struct GameScoreObj {
    u8 pad0[0x85DC];
    u8 stepIndex;                       // current step of the pattern
    u8 pad85DD[3];
    u8 moveDone;                        // 1 once the player did the step's foot/jump move
    u8 matchDone[2];                    // per pom-pom, 1 once match reached 7 (all checks passed)
    u8 match[2];
    u8 pad85E5[3];
    s16 pointLast;
    u8 pad85EA[2];
    ScoreStepView *pattern;             // current dance pattern (array of 8-byte steps)
} GameScoreObj;

// An arm of a dance step as Banana_GameArmDirDistance_80105FE8 reads it.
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

// The game object as Banana_GameArmDirDistance_80105FE8 reads it.
typedef struct GameArmObj {
    u8 pad0[0x8F8];
    u8 unk8F8[4][11];                   // a byte view of the player dancer's arm-input blocks: unk8F8[i][10] = +0x6D4 + 0x22E + 11i = Ent1.dir of pom-pom i
    u8 pad[0x85DC - 0x8F8 - 44];
    u8 stepIndex;                       // current step of the pattern
    u8 pad85DD[0x85EC - 0x85DD];
    ArmDirStepView *pattern;            // current dance pattern (array of 8-byte steps)
} GameArmObj;

// An arm of a dance step as Banana_GameCheckStep_80106090 reads it.
typedef struct CheckArmView {
    u8 a;
    u8 b;
    u8 c;
} CheckArmView;

// A dance step as Banana_GameCheckStep_80106090 reads it.
typedef struct CheckStepView {
    u8 x;
    u8 y;
    CheckArmView s[2];
} CheckStepView;

// An arm-input entry of the player dancer as Banana_GameCheckStep_80106090 reads it.
typedef struct CheckArmInput {
    u8 v0;
    u8 v1;
    u8 v2;
    u8 pad[8];
} CheckArmInput;

// The player dancer (+0x6D4) as Banana_GameCheckStep_80106090 reads it.
typedef struct CheckDancerView {
    u8 pad0[0x22C];
    CheckArmInput ent[2];
} CheckDancerView;

// The game object as Banana_GameCheckStep_80106090 reads it.
typedef struct GameCheckObj {
    u8 pad0[0x6D4];
    CheckDancerView sub;
    u8 pad916[0x91C - 0x916];
    u8 playerMove;                      // player dancer's move (+0x6D4 + 0x248)
    u8 pad91D[0x85DC - 0x91D];
    u8 stepIndex;                       // current step of the pattern
    u8 pad85DD[3];
    u8 moveDone;                        // 1 once the player did the step's foot/jump move
    u8 matchDone[2];                    // per pom-pom, 1 once match reached 7 (all checks passed)
    u8 match[2];
    u8 pad85E5[7];
    CheckStepView *pattern;             // current dance pattern (array of 8-byte steps)
} GameCheckObj;

// The game object as Banana_GameDrawDebug_80106298 reads it. Field names are the labels of the debug overlay's own
// format strings (MINI3.EXE D_801000DC_elapsedFmt...D_80100164_sumFmt).
typedef struct GameDebugObj {
    u8 pad0[0x85D8];
    s16 elapsed;                        // 0x85D8 "ELAPSED"
    s16 loop;                           // 0x85DA "LOOP" (printed + 1)
    u8 pad85DC;
    u8 span;                            // 0x85DD "SPAN"
    s8 timing;                          // 0x85DE "TIMING"
    u8 pad85DF[4];
    u8 match[2];                        // 0x85E3 left / right pom-pom check bits (Banana_GameCheckStep): & 4 = "MOVE" OK, & 1 = "POS" OK
    u8 pad85E5;
    s16 sum;                            // 0x85E6 "SUM"
    s16 pointLast;                      // 0x85E8 "POINT LAST"
    u8 level;                           // 0x85EA "LEVEL" (printed + 1)
    s8 phase;                           // 0x85EB "PHASE" (printed as 5 - phase)
} GameDebugObj;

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
extern PatternBlock D_80115E68_patternSet0[];
extern PatternBlock D_80115FA8_patternSet1[];
extern PatternBlock D_801160E8_patternSet2[];
extern PatternBlock D_80116228_patternSet3[];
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
extern void Banana_BgDestroy_80101E48(GameObj *, s32);
extern void __builtin_delete(GameObj *);
extern void sprintf(char *, char *, ...);
extern void Banana_DebugTextPrint_80107338(void *, s32, s32, s32, char *, s32);
extern void Banana_BgInit_80101E7C(u8 *);
extern void Banana_DancerInit_80102334(void *, s32, s32);
extern void Banana_DebugTextInit_801070E4(void *, s32, s32, s32, s32);
extern void Banana_CaptionInit_80106648(void *, s32, s32, s32, s32);
extern void Banana_CaptionSetText_801069D8(u8 *, u8 *);
extern void Banana_DancerControl_80102C50(u8 *, PadInfo *);
extern void Banana_DancerClearArmStates_8010269C(u8 *);
extern void Banana_DancerSetBounce_8010278C(u8 *, u8);
extern void Banana_CaptionUpdate_80106BC8(u8 *);
extern void Banana_CaptionSetMode_80106BA0(u8 *, s32);
extern void Banana_DebugTextDraw_8010754C(u8 *, s32);
extern void Banana_CaptionDraw_80106CC8(u8 *, s32);

void Banana_GameResetPhase_80105268(u8 *p);
void Banana_GameDemo_80105378(GameDemoObj *o, PadInfo *pad, s32 disp);
void Banana_GamePlay_8010572C(u8 *obj, PadInfo *pad, s32 disp);
s32 Banana_GameCueStep_80105CDC(GameCueObj *o);
void Banana_GameScoreStep_80105DC0(GameScoreObj *o);
u8 Banana_GameArmDirDistance_80105FE8(GameArmObj *o, s32 i, s32 dir);
void Banana_GameCheckStep_80106090(GameCheckObj *o);
void Banana_GameDrawDebug_80106298(GameDebugObj *o, s32 disp);

// ---- Create, destroy and init --------------------------------------------

GameObj *Banana_GameCreate_80105014(GameObj *obj) {
    DancerObj *p;
    s32 i;
    obj->vtable = D_80100174_gameVtable;
    Banana_BgCreate_80101E34(obj);
    p = obj->dancers;

    for (i = 1; i != -1; i--) {
        Banana_DancerCreate_801022EC(p);
        p++;
    }

    Banana_DancerCreate_801022EC(&obj->playerDancer);
    Banana_DebugTextCreate_8010709C(obj->pad924);
    Banana_CaptionCreate_801065F4(obj->caption);
    return obj;
}

void Banana_GameDestroy_801050A4(GameObj *obj, s32 flags) {
    DancerObj *p;
    DancerObj *base;

    obj->vtable = D_80100174_gameVtable;
    Banana_CaptionDestroy_80106610(obj->caption, 2);
    Banana_DebugTextDestroy_801070B0(obj->pad924, 2);
    Banana_DancerDestroy_80102300(&obj->playerDancer, 2);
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

void Banana_GameInit_80105184(u8 *obj) {
    GameInitHi *h = (GameInitHi *)(obj + 0x8000);
    h->debugOn = 1;
    h->elapsed = 0;
    h->loop = 0;
    h->unk5D5 = 0;
    h->span = 0;
    h->stepIndex = 0;
    h->span = 0;
    h->sum = 0;
    h->pointLast = 0;
    h->pattern = 0;
    h->level = 0;
    Banana_GameResetPhase_80105268(obj);
    Banana_BgInit_80101E7C(obj);
    Banana_DancerInit_80102334(obj + 0x234, 0x14, 0x54);
    Banana_DancerInit_80102334(obj + 0x484, 0xF0, 0x54);
    Banana_DancerInit_80102334(obj + 0x6D4, 0x84, 0x5E);
    Banana_DebugTextInit_801070E4(obj + 0x924, 0x280, 0, 0x300, 0x1F0);
    Banana_CaptionInit_80106648(obj + 0x596C, 0xA, 0xD2, 0x2C0, 0);
    h->state = 1;
    h->subState = 0;
}

void Banana_GameResetPhase_80105268(u8 *p) {
    p[0x85EB] = 4;
}

// ---- The update: demo and play -------------------------------------------

void Banana_GameUpdate_8010527C(GameStateObj *o, PadInfo *pad, s32 disp) {
    switch (o->state) {
    case 0:
        Banana_GameDemo_80105378((GameDemoObj *)o, pad, disp);
        break;
    case 1:
        Banana_GamePlay_8010572C((u8 *)o, pad, disp);
        break;
    case 2:
        break;
    }
}

void func_801052D4(GameStateObj *o) {
    Banana_DancerSetMove_80104234((u8 *)o + 0x234, rand() % 4);
    Banana_DancerSetMove_80104234((u8 *)o + 0x484, rand() % 4);
    Banana_DancerSetMove_80104234((u8 *)o + 0x6D4, rand() % 4);
}

void Banana_GameDemo_80105378(GameDemoObj *o, PadInfo *pad, s32 disp) {
    if (pad->held & 0x800) {
        o->state = 1;
        o->subState = 0;
        Banana_DancerReset_801026C0(&o->sub[0]);
        Banana_DancerReset_801026C0(&o->sub[1]);
        Banana_DancerReset_801026C0(&o->sub[2]);
    }

    if (--o->beatTimer < 0) {
        o->beatTimer = 0x30;
        Banana_DancerSetMove_80104234(&o->sub[0], rand() % 4);
        Banana_DancerSetMove_80104234(&o->sub[1], rand() % 4);
        Banana_DancerSetMove_80104234(&o->sub[2], rand() % 4);
    }

    Banana_DancerStepBounce_80102750(&o->sub[0]);
    Banana_DancerAnimate_801042A8(&o->sub[0]);
    Banana_DancerAnimate_801042A8(&o->sub[1]);
    Banana_DancerAnimate_801042A8(&o->sub[2]);
    Banana_DancerDraw_80102BCC(&o->sub[0], disp);
    Banana_DancerDraw_80102BCC(&o->sub[1], disp);
    Banana_DancerDraw_80102BCC(&o->sub[2], disp);
    Banana_BgDraw_80102268(o, disp);
}

void Banana_GameCheckLevelUp_80105504(u8 *o) {
    GameLevelHi *h = (GameLevelHi *)(o + 0x8000);
    LevelThresholds t = D_80118CDC_levelThresholds;
    s16 (*v)[3] = &t.v;

    if (h->level >= 3) { h->loop++; h->level = 0; h->sum = 0; }
    else if ((*v)[h->level] < h->sum) { h->level++; }
}

void Banana_GamePickPattern_80105590(GamePickObj *o) {
    s32 r;
    s32 k;
    GamePickHi *h;

    r = rand() % 10;
    h = &o->hi;
    switch ((D_80116388_levelPatterns[h->level])[r]) {
    case 0:
        r = rand();
        k = r % 4;
        h->pattern = &D_80115E68_patternSet0[k];
        break;
    case 1:
        r = rand();
        k = r % 4;
        h->pattern = &D_80115FA8_patternSet1[k];
        break;
    case 2:
        r = rand();
        k = r % 4;
        h->pattern = &D_801160E8_patternSet2[k];
        break;
    case 3:
        k = rand() % 3;
        h->pattern = &D_80116228_patternSet3[k];
        break;
    }
}

// Banana_GameCheckLevelUp_80105504 as Banana_GamePlay inlines it.
static inline void check_level_up(u8 *o) {
    LevelThresholds t;
    GamePlayHi *h;
    t = D_80118CDC_levelThresholds;
    h = (GamePlayHi *)(o + 0x8000);
    if (h->level >= 3) {
        h->loop++;
        h->level = 0;
        h->sum = 0;
    } else if (t.v[h->level] < h->sum) {
        h->level++;
    }
}

#define H ((GamePlayHi *)(obj + 0x8000))

void Banana_GamePlay_8010572C(u8 *obj, PadInfo *pad, s32 disp) {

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
            check_level_up(obj);
            H->phase = 4;
        }

        Banana_GamePickPattern_80105590((GamePickObj *)obj);
        Banana_CaptionSetText_801069D8(obj + 0x596C, D_80116358_captionText);
        H->stepIndex = 0;
        H->span = 0;
        H->beatTimer = 0x30;
        H->timing = Banana_GameCueStep_80105CDC((GameCueObj *)obj);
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
                H->timing = Banana_GameCueStep_80105CDC((GameCueObj *)obj);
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
            Banana_GameScoreStep_80105DC0((GameScoreObj *)obj);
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
        Banana_GameCheckStep_80106090((GameCheckObj *)obj);
        break;
    }

    if (H->debugOn) {
        Banana_GameDrawDebug_80106298((GameDebugObj *)obj, disp);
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

// ---- Steps: cue, score and check -----------------------------------------

s32 Banana_GameCueStep_80105CDC(GameCueObj *o) {
    s32 i;

    for (i = 0; i < 2; i++) {
        Banana_DancerSetArms_80104390((u8 *)o + 0x234 + i * 0x250,
                      o->pattern[o->stepIndex].r0, o->pattern[o->stepIndex].g0, o->pattern[o->stepIndex].b0,
                      o->pattern[o->stepIndex].r1, o->pattern[o->stepIndex].g1, o->pattern[o->stepIndex].b1);
    }

    return o->pattern[o->stepIndex].len * 24;
}

void Banana_GameScoreStep_80105DC0(GameScoreObj *o) {
    s32 i;

    o->pointLast = 100;

    if (o->pattern[o->stepIndex].flag != 0 && o->moveDone == 0) {
        o->pointLast = 80;
    }

    for (i = 0; i < 2; i++) {
        if (((u8 *)o + i)[0x85E1] != 0) {
            continue;
        }

        switch (o->pattern[o->stepIndex].t[i].mode) {
        case 0:
            if (((u8 *)o + i)[0x85E3] & 3) {
                break;
            }

            // goto penalty / c3: cases share the penalty tails; copying them into each case changes the code; needed for the byte match
            goto penalty;
        case 1:
            if (!(((u8 *)o + i)[0x85E3] & 4) || o->pattern[o->stepIndex].t[i].tgt == 0) {
                goto penalty;
            }

            o->pointLast -= D_801163B0_posePenalty[Banana_GameArmDirDistance_80105FE8((GameArmObj *)o, i, 1)];
            break;
        case 2:
            if (!(((u8 *)o + i)[0x85E3] & 4)) {
                goto penalty;
            }

            o->pointLast -= D_801163BC_turnPenalty[Banana_GameArmDirDistance_80105FE8((GameArmObj *)o, i, -1)];
            break;
        case 3:
            if (((u8 *)o + i)[0x85E3] & 4) {
                goto c3;
            }

        penalty:
            o->pointLast -= 50;
            break;
        c3:
            o->pointLast -= D_801163BC_turnPenalty[Banana_GameArmDirDistance_80105FE8((GameArmObj *)o, i, 1)];
            break;
        }
    }

    if (o->pointLast < 0) {
        o->pointLast = 0;
    }
}

u8 Banana_GameArmDirDistance_80105FE8(GameArmObj *o, s32 i, s32 dir) {
    u8 n = 0;
    s8 target = o->pattern[o->stepIndex].t[i].target;
    s8 cur = o->unk8F8[i][10];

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

void Banana_GameCheckStep_80106090(GameCheckObj *o) {
    s32 i;
    CheckArmInput *e;
    CheckArmInput *e2;
    CheckDancerView *s;
    u8 y = o->pattern[o->stepIndex].y;

    if (o->moveDone == 0) {
        switch (o->playerMove) {
        case 1:
            if (y == 1) {
                o->moveDone = 1;
            }
            break;
        case 2:
            if (y == o->playerMove) {
                o->moveDone = 1;
            }
            break;
        case 3:
            if (y == o->playerMove) {
                o->moveDone = 1;
            }
            break;
        }
    }

    for (i = 0; ({ s32 t = i; t < 2; }); i++) {
        if (o->matchDone[i] == 1) {
            continue;
        }

        o->match[i] = 0;
        s = &o->sub;
        e = &s->ent[i];
        e2 = e;

        if (e->v2 == o->pattern[o->stepIndex].s[i].a) {
            o->match[i] = 1;
        }

        if (e->v1 == 1) {
            o->match[i] |= 2;
        }

        switch (e2->v0) {
        case 1:
            break;
        case 2:
            if (o->pattern[o->stepIndex].s[i].b == 2) {
                o->match[i] |= 4;
            }
            break;
        case 3:
            if (o->pattern[o->stepIndex].s[i].b == 3) {
                o->match[i] |= 4;
            }
            break;
        case 4:
            if (o->pattern[o->stepIndex].s[i].b == 1) {
                o->match[i] |= 4;
            }
            break;
        }

        if (o->match[i] == 7) {
            o->matchDone[i] = 1;
        }
    }
}

// ---- Debug overlay -------------------------------------------------------

void Banana_GameDrawDebug_80106298(GameDebugObj *o, s32 disp) {
    char buf[32];

    sprintf(buf, D_801000DC_elapsedFmt, o->elapsed);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, disp, 8, 2, buf, 0);
    sprintf(buf, D_801000E8_loopFmt, o->loop + 1);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, disp, 11, 3, buf, 0);
    sprintf(buf, D_801000F4_levelFmt, o->level + 1);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, disp, 10, 4, buf, 0);
    sprintf(buf, D_80100100_phaseFmt, 5 - o->phase);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, disp, 10, 5, buf, 0);
    sprintf(buf, D_8010010C_spanFmt, o->span);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, disp, 11, 6, buf, 0);
    sprintf(buf, D_80100118_timingFmt, o->timing);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, disp, 9, 7, buf, 0);
    sprintf(buf, D_80100124_leftMoveFmt, (o->match[0] & 4) ? D_80118CE4_okStr : D_80118CE8_ngStr);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, disp, 22, 2, buf, 0);
    sprintf(buf, D_80100134_posFmt, (o->match[0] & 1) ? D_80118CE4_okStr : D_80118CE8_ngStr);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, disp, 29, 3, buf, 0);
    sprintf(buf, D_80100140_rightMoveFmt, (o->match[1] & 4) ? D_80118CE4_okStr : D_80118CE8_ngStr);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, disp, 22, 4, buf, 0);
    sprintf(buf, D_80100134_posFmt, (o->match[1] & 1) ? D_80118CE4_okStr : D_80118CE8_ngStr);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, disp, 29, 5, buf, 0);
    sprintf(buf, D_80100150_pointLastFmt, o->pointLast);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, disp, 22, 7, buf, 0);
    sprintf(buf, D_80100164_sumFmt, o->sum);
    Banana_DebugTextPrint_80107338((u8 *)o + 0x924, disp, 29, 8, buf, 0);
}
