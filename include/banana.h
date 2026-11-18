// banana.h: MINI3.EXE's game (src/minigames/banana): the objects its functions share.
// Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef BANANA_H
#define BANANA_H

#include "libgpu.h"
#include "pad.h"

// The display object (0x170 bytes): two ordering tables and the draw / display environments of the double buffer.
// The Banana_Disp* functions take it first, like a C++ object (its vtable pointer is the last word).
typedef struct BananaDisp {
    u32 ot[2][16];          // 0x000 two 16-entry ordering tables, [0] at +0, [1] at +0x40
    u32 *curOt;             // 0x080 ordering table being filled this frame (ot[bufIndex])
    u8 bufIndex;            // 0x084 double-buffer index 0/1 (Banana_DispGetBufIndex_80101444 returns it)
    u8 clearBg;             // 0x085 auto-clear flag, copied into both DRAWENV.isbg
    u8 r;                   // 0x086 background colour
    u8 g;                   // 0x087
    u8 b;                   // 0x088
    DRAWENV drawEnv[2];     // 0x08C DRAWENV per buffer
    DISPENV dispEnv[2];     // 0x144 DISPENV per buffer
    struct BananaVtableSlot *vtable; // 0x16C C++ vtable pointer (D_80100000_dispVtable)
} BananaDisp;

// An analog stick reading, raw bytes (0x80 = centre).
typedef struct BananaStick {
    u8 x;                   // 0x0
    u8 y;                   // 0x1
} BananaStick;

// A C++ vtable slot as MINI3's compiler lays it out: the this-pointer adjustment, then the function. Slot 0 is
// empty; slot 1 is the destructor, the classes' only virtual function (the Banana_*Destroy functions, (this, flags)):
// Banana_GameDestroy_801050A4 calls a dancer's through it with this + delta.
typedef struct BananaVtableSlot {
    s16 delta;              // 0x0 added to this before the call
    s16 unk2;               // 0x02 no access in retail or the prototype
    void (*fn)(void *, s32); // 0x4
} BananaVtableSlot;

// The pad object (0x74 bytes, Banana_PadCreate_80101450): both controller ports through libpad, read once a frame by
// Banana_PadUpdate_801018A8.
typedef struct BananaPad {
    s32 state[2];           // 0x00 per port: BANANA_PAD_NONE, 1 found (PadGetState 2), BANANA_PAD_STABLE
                            //      (PadGetState 6), 3 main mode set (Banana_PadCheckPort_801015A4)
    PadRecv rx[2];          // 0x08 PadInitDirect receive buffers, port 0 and 1
    u8 connected[2];        // 0x4C per port (Banana_PadSetConnected_8010180C)
    u8 actAlignPending[2];  // 0x4E 1 = PadSetActAlign still to be sent for this port
    u8 motor[2][2];         // 0x50 PadSetAct actuator bytes, 2 per port
    s32 motorTimer[2][2];   // 0x54 frames left per motor; below 0 it is held at 0 and the motor byte cleared
    u16 held[2];            // 0x64 buttons down per port, PAD_* bits
    BananaStick leftStick[2];  // 0x68 left stick per port (receive bytes 6/7)
    BananaStick rightStick[2]; // 0x6C right stick per port (receive bytes 4/5)
    void *vtable;           // 0x70 C++ vtable pointer (D_80100010_padVtable)
} BananaPad;

// BananaPad.state, from the code: its one reader is Banana_PadCheckPort_801015A4. NONE: no pad seen on the port yet
// (written at creation and when PadGetState reports PadStateDiscon); only a port read as NONE is moved on by
// PadStateFindCTP1 (to 1) or PadStateStable (to STABLE), and on a disconnect a port not NONE is marked unconnected.
// STABLE: read as "set the main mode now" (the port then goes to 3). 1 and 3 are only read as not NONE and stay
// numbers.
#define BANANA_PAD_NONE 0
#define BANANA_PAD_STABLE 2

// A pom-pom's move (0xE bytes, BananaDancer.arm[2]): Banana_DancerArmStart_80104410 starts it, Banana_DancerArmUpdate_801046C4
// steps it each frame, as a linear move (state 1, Banana_DancerArmMove_80104F30) or a turn (state 2,
// Banana_DancerArmRotate_80104DD4).
typedef struct BananaArmMove {
    u8 state;               // 0x0 BANANA_ARM_MOVE_* (ArmUpdate also sends 3 to ArmRotate, but nothing sets it)
    u8 cur;                 // 0x1 current pose index (D_80115E40_armPoses / D_80115E54_armAngles)
    u8 dst;                 // 0x2 target pose index
    s8 posX;                // 0x3 pom-pom offset X x4, the output of the move
    s8 posY;                // 0x4 pom-pom offset Y x4
    u8 unk5;                // 0x05 no access in retail or the prototype
    union {
        struct {
            s8 tx, ty;      // 0x6 target position
            s8 x, y;        // 0x8 interpolated position
            s8 dx, dy;      // 0xA step per frame
        } line;             // 0x6 linear move
        struct {
            s16 ang0;       // 0x6 target angle
            s16 ang;        // 0x8 current angle
            s16 step;       // 0xA angle step per frame
        } turn;             // 0x6 turn
    } u;                    // 0x6 the move's own state, by state
    s8 count;               // 0xC frames left (ArmStart's dur argument)
} BananaArmMove;

// A pom-pom's stick input (11 bytes, BananaDancer.input[2]); only the player's dancer reads the stick
// (Banana_DancerArmInput_80103064), every dancer shakes its pom-poms through it.
typedef struct BananaArmInput {
    u8 prev;                // 0x0 state before the shake
    u8 state;               // 0x1 0 idle, 1 shake, 2/3 turning one way / the other, 4 moving
    u8 dir;                 // 0x2 stick direction 1-8, 0 none
    u8 dir2;                // 0x3 direction when the state was entered
    s8 cnt;                 // 0x4 shake flips left
    s8 timer;               // 0x5 frames to the next flip
    s8 jx;                  // 0x6 random -1..1 shake offset X
    s8 jy;                  // 0x7 random -1..1 shake offset Y
    s8 x;                   // 0x8 stick position X last frame
    s8 y;                   // 0x9 stick position Y last frame
    u8 flag;                // 0xA 1 once a turn reached its direction
} BananaArmInput;

// A foot lift in progress (BananaDancer.lift[2]; Banana_DancerLiftFoot_8010415C).
typedef struct BananaFootLift {
    u8 pos;                 // 0x0 index into D_80115DDC_footLiftTable
    u8 mode;                // 0x1 BANANA_LIFT_*
} BananaFootLift;

// A dancer (0x250 bytes, Banana_DancerCreate_801022EC; BananaGame holds three). Its six parts, in prims / pos / off
// order: 0 and 1 the feet, 2 the body, 3 the head, 4 and 5 the pom-poms (Banana_DancerInit_80102334's CLUTs).
typedef struct BananaDancer {
    POLY_FT4 prims[2][6];   // 0x000 one quad per part, per buffer
    Vec2s pos[6];           // 0x1E0 part positions
    Vec2s off[6];           // 0x1F8 per-part offset added to pos this frame
    BananaArmMove arm[2];   // 0x210 per pom-pom
    BananaArmInput input[2]; // 0x22C per pom-pom
    u8 jumpPos;             // 0x242 index into the jump tables
    u8 jumpMode;            // 0x243 BANANA_JUMP_* (Banana_DancerJump_80103F58)
    BananaFootLift lift[2]; // 0x244 per foot
    u8 move;                // 0x248 0 none, 1 lift foot 0, 2 lift foot 1, 3 jump (Banana_DancerSetMove_80104234)
    u8 bounceState;         // 0x249 BANANA_BOUNCE_*; 1 is read like WAIT, never written (Banana_DancerBounce_80103E5C)
    BananaVtableSlot *vtable; // 0x24C C++ vtable pointer (D_801000B8_dancerVtable)
} BananaDancer;

// The background (0x234 bytes, Banana_BgCreate_80101E34): seven quads per buffer (Banana_BgInit_80101E7C).
typedef struct BananaBg {
    POLY_FT4 prims[2][7];   // 0x000
    void *vtable;           // 0x230 C++ vtable pointer (D_80100068_bgVtable)
} BananaBg;

// One 16x16 16-bit glyph image of the caption bar (Banana_CaptionBuildGlyphs_80106DF0).
typedef struct BananaGlyph {
    u16 px[16][16];
} BananaGlyph;

// The caption bar (0x2C68 bytes, Banana_CaptionCreate_801065F4): up to 19 Shift-JIS glyphs, built into VRAM and
// revealed, then recoloured, by a count list (Banana_CaptionUpdate_80106BC8).
typedef struct BananaCaption {
    POLY_F4 bg[2];          // 0x000 bar background per buffer
    POLY_FT4 glyphs[2][19]; // 0x030 one quad per glyph, per buffer
    u16 x;                  // 0x620 screen X of the bar text
    u16 y;                  // 0x622 screen Y of the text
    u16 vramX;              // 0x624 glyph area in VRAM: x (RECT)
    u16 vramY;              // 0x626 glyph area in VRAM: y
    u16 vramW;              // 0x628 glyph area width (0x130)
    u16 vramH;              // 0x62A glyph area height (0x10)
    BananaGlyph tex[19];    // 0x62C glyph images
    u16 text[20];           // 0x2C2C Shift-JIS caption text (2 bytes per glyph)
    s8 *data;               // 0x2C54 caption data: count list, text at +9 (0 = none)
    s8 *listPtr;            // 0x2C58 cursor into the count list (-1 = end); mode 0 reveals that many glyphs, mode 1
                            //        highlights them
    u8 mode;                // 0x2C5C BANANA_CAPTION_* (Banana_CaptionSetMode_80106BA0)
    u8 shown;               // 0x2C5D glyphs revealed so far
    u8 highlighted;         // 0x2C5E glyphs recoloured so far
    u8 glyphCount;          // 0x2C5F glyphs in the text
    s8 timer;               // 0x2C60 frames to the next list step (0x30 reload)
    void *vtable;           // 0x2C64 C++ vtable pointer (D_80100198_captionVtable)
} BananaCaption;

// The debug text overlay (0x5048 bytes, Banana_DebugTextCreate_8010709C).
typedef struct BananaDebugText {
    POLY_FT4 glyphs[256][2]; // 0x0000 one quad per character, per buffer
    POLY_F4 bg[2];          // 0x5000 black box behind the text, one per buffer
    s32 count;              // 0x5030 glyph quads used this frame
    s32 vramX;              // 0x5034 glyph cell area VRAM x (tx)
    s32 vramY;              // 0x5038 glyph cell area VRAM y (ty)
    s32 clutX;              // 0x503C CLUT x (cx)
    s32 clutY;              // 0x5040 CLUT y (cy)
    void *vtable;           // 0x5044 C++ vtable pointer (D_801001A8_debugTextVtable)
} BananaDebugText;

// A pom-pom's part of a dance step (Banana_DancerSetArms_80104390's arguments).
typedef struct BananaDanceArm {
    u8 dst;                 // 0x0 pom-pom target direction (Banana_GameCheckStep_80106090 compares the arm input's direction)
    u8 mode;                // 0x1 BANANA_STEP_ARM_*: how the CPU dancers move the pom-pom and how
                            //     Banana_GameScoreStep_80105DC0 scores the player's
    u8 dur;                 // 0x2 pom-pom move duration
} BananaDanceArm;

// One step of a dance pattern, 8 bytes.
typedef struct BananaDanceStep {
    u8 len;                 // 0x0 step length in 24-frame units
    u8 move;                // 0x1 the step's foot/jump move for Banana_DancerSetMove_80104234; nonzero: Banana_GameScoreStep_80105DC0
                            //     wants the move done
    BananaDanceArm arm[2];  // 0x2 per pom-pom
} BananaDanceStep;

// The game object's fields from +0x8000 (BananaGame.hi): the code reaches them through that address. Field names
// marked "in the debug overlay" are the labels of its own format strings (D_801000DC_elapsedFmt ..
// D_80100164_sumFmt, Banana_GameDrawDebug_80106298).
typedef struct BananaGameHi {
    u8 pad0[0x5D4];         // 0x000 the end of the caption bar (BananaGame.caption); this view only reaches the fields
                            //      from 0x5D4
    u8 state;               // 0x5D4 BANANA_GAME_* (Banana_GameUpdate_8010527C also has an empty case 2)
    s8 beatTimer;           // 0x5D5 frames left in the 0x30-frame beat; the demo reloads it to 0x30 below 0 (a new random
                            //       move every 49 frames)
    u8 debugOn;             // 0x5D6 debug overlay shown
    s16 elapsed;            // 0x5D8 "ELAPSED" in the debug overlay
    union { s16 s; u16 u; } loop; // 0x5DA "LOOP" in the debug overlay (printed + 1); Banana_GameCheckLevelUp_80105504
                            //       counts it as a u16
    u8 stepIndex;           // 0x5DC current step of the pattern
    u8 span;                // 0x5DD "SPAN" in the debug overlay
    s8 timing;              // 0x5DE "TIMING" in the debug overlay
    u8 subState;            // 0x5DF play phase (Banana_GamePlay_8010572C): 0/1 pick a pattern, 2 dancers 0 and 1 step
                            //       through it, 3 set up the pad turn, 4 pad turn scored by Banana_GameScoreStep_80105DC0
    u8 moveDone;            // 0x5E0 1 once the player did the step's foot/jump move
    u8 matchDone[2];        // 0x5E1 per pom-pom, 1 once match reached 7 (all checks passed)
    u8 match[2];            // 0x5E3 left / right pom-pom check bits (Banana_GameCheckStep_80106090): & 4 = "MOVE" OK,
                            //       & 1 = "POS" OK
    s16 sum;                // 0x5E6 "SUM" in the debug overlay
    s16 pointLast;          // 0x5E8 "POINT LAST" in the debug overlay
    u8 level;               // 0x5EA "LEVEL" in the debug overlay (printed + 1)
    s8 phase;               // 0x5EB "PHASE" in the debug overlay (printed as 5 - phase)
    BananaDanceStep *pattern; // 0x5EC current dance pattern (array of 8-byte steps)
    void *vtable;           // 0x5F0 C++ vtable pointer (D_80100174_gameVtable)
} BananaGameHi;

// BananaGameHi.state, from the code: Banana_GameUpdate_8010527C runs Banana_GameDemo_80105378 for DEMO (the three
// dancers given random moves every 49 frames) and Banana_GamePlay_8010572C for PLAY; GameDemo writes PLAY when the
// buttons word holds Start, GamePlay writes DEMO when it holds Select, each resetting the three dancers;
// Banana_GameInit writes PLAY. Its case 2 does nothing and nothing writes 2. Banana_Main_80100DB8's loop ends MINI3 in
// the same frame whenever that word holds Start or Select, so play never reaches DEMO. Seen in RAM in a scene saved
// with the state written 0 by hand (MINI3 also started by hand, with stand-in textures): 0 until PAD_START was written
// by hand into the buttons word at GameDemo's entry, PLAY from the first row of that write; MINI3 then ended (the word
// kept the Start value to the end, subState stayed 0; the screenshots up to 179 VSyncs after it still show the dancers
// as before, those from 199 VSyncs after it black or "Now Loading..." in white), so the play itself is from the code.
#define BANANA_GAME_DEMO 0
#define BANANA_GAME_PLAY 1

// The game object (0x85F4 bytes, Banana_GameCreate_80105014; a local of Banana_Main_80100DB8).
typedef struct BananaGame {
    BananaBg bg;            // 0x0000
    BananaDancer dancers[3]; // 0x0234 Banana_GamePlay_8010572C drives 0 and 1 from the pattern, and dancer 2, the
                            //        player's, from the pad via Banana_DancerControl_80102C50
    BananaDebugText debugText; // 0x0924
    u8 caption[0x8000 - 0x596C]; // 0x596C the start of the caption bar (a BananaCaption, 0x2C68 bytes; hi holds its end)
    BananaGameHi hi;        // 0x8000
} BananaGame;

extern void Banana_LoadDebugFont_80100F40(void);
extern void Banana_DispInit_801010C0(BananaDisp *obj,s16 x,s16 y,s16 x2,s16 y2,s16 w,s16 h,u8 flag,u8 r,u8 g,u8 b);
extern void Banana_DispSetClearBg_80101294(BananaDisp *o, u8 f);
extern void Banana_DispSetBgColor_801012B0(BananaDisp *o, s32 r, s32 g, s32 b);
extern void Banana_DispAddPrim_8010141C(BananaDisp *obj, void *prim, s32 idx);
extern void Banana_PadInit_80101514(BananaPad *obj,u8 connected0,u8 connected1);
#ifndef DECLARES_Banana_PadSetConnected_8010180C
extern void Banana_PadSetConnected_8010180C(BananaPad *pad, s32 port, s8 value);
#endif
extern void Banana_PadMotorPulse_80101818(BananaPad *a, s32 b, s32 c, u8 d);
extern void Banana_PadSetMotor_80101844(BananaPad *pad, s32 port, s32 motor, u8 val, s32 frames, u8 force);
extern s32 Banana_LoadTim_801019F8(u32 *, int, int, int, int, RECT *);
extern s32 Banana_LoadTimFile_80101B8C(char *, int, int, int, int, RECT *);
extern BananaBg *Banana_BgCreate_80101E34(BananaBg *self);
extern void Banana_BgDraw_80102268(BananaBg *obj, BananaDisp *context);
extern BananaDancer *Banana_DancerCreate_801022EC(BananaDancer *self);
#ifndef DECLARES_Banana_DancerStepBounce_80102750
extern void Banana_DancerStepBounce_80102750(void);
#endif
extern void Banana_DancerSetBounce_8010278C(s32 obj, u8 frame);
extern void Banana_DancerUpdatePrims_80102798(BananaDancer *o, s32 idx);
extern void Banana_DancerDraw_80102BCC(BananaDancer *obj, BananaDisp *context);
extern s32 Banana_DancerArmRotStep_801045F0(BananaDancer *self, s32 arm, s16 step);
extern void Banana_CaptionInit_80106648(BananaCaption *o, s16 x, s16 y, s16 tx, s16 ty);
extern void Banana_CaptionClearVram_801068EC(s32 self);
extern void Banana_CaptionSetText_801069D8(BananaCaption *self, s8 *text);
extern void Banana_CaptionSetMode_80106BA0(BananaCaption *self, u8 mode);
extern s32 Banana_CaptionUpdate_80106BC8(BananaCaption *o);
extern void Banana_CaptionDraw_80106CC8(BananaCaption *self, BananaDisp *disp);
extern void Banana_GlyphFromKrom_80106FA4(void *unused, u8 *name, u16 *dst);
extern BananaDebugText *Banana_DebugTextCreate_8010709C(BananaDebugText *self);
extern void Banana_DebugTextPrint_80107338(BananaDebugText *o, BananaDisp *a, s32 x, s32 y, u8 *str, s32 unused);
extern void Banana_DebugTextDraw_8010754C(BananaDebugText *o, BananaDisp *a);

// src/minigames/banana/game/caption.c
extern BananaCaption *Banana_CaptionCreate_801065F4(BananaCaption *self);
extern void Banana_CaptionDestroy_80106610(BananaCaption *obj, s32 flags);

// src/minigames/banana/game/game.c
extern void Banana_GameUpdate_8010527C(BananaGame *o, BananaPad *pad, s32 disp);
extern BananaGame *Banana_GameCreate_80105014(BananaGame *obj);
extern void Banana_GameDestroy_801050A4(BananaGame *obj, s32 flags);
extern void Banana_GameInit_80105184(BananaGame *obj);

// src/minigames/banana/game/Banana_DancerArmMove_80104F30.c
extern void Banana_DancerArmMove_80104F30(BananaDancer *o, s32 i);

// src/minigames/banana/game/Banana_DancerSetMove_80104234.c
extern void Banana_DancerSetMove_80104234(BananaDancer *d, u8 move);

// src/minigames/banana/system/Gcc_main_80107628.c
extern void Gcc_main_80107628(void);

// src/minigames/banana/game/Banana_CaptionLayout_80106920.c
extern void Banana_CaptionLayout_80106920(BananaCaption *self);

// src/minigames/banana/game/Banana_DancerArmRotate_80104DD4.c
extern void Banana_DancerArmRotate_80104DD4(BananaDancer *o, s32 i);

// src/minigames/banana/game/Banana_DancerClearArmStates_8010269C.c
extern void Banana_DancerClearArmStates_8010269C(BananaDancer *p);

// src/minigames/banana/game/Banana_DancerSetArms_80104390.c
extern void Banana_DancerSetArms_80104390(BananaDancer *obj,u8 dst0,u8 mode0,u8 dur0,u8 dst1,u8 mode1,u8 dur1);

// src/minigames/banana/game/Banana_DebugTextInit_801070E4.c
extern void Banana_DebugTextInit_801070E4(BananaDebugText *o, s32 tx, s32 ty, s32 cx, s32 cy);

// src/minigames/banana/game/Banana_DancerReset_801026C0.c
extern void Banana_DancerReset_801026C0(BananaDancer *obj);

// src/minigames/banana/game/Banana_DispSetEnvs_801011B0.c
extern void Banana_DispSetEnvs_801011B0(BananaDisp *obj,s16 x,s16 y,s16 x2,s16 y2,s16 w,s16 h);

// src/minigames/banana/game/Banana_PadUpdate_801018A8.c
extern void Banana_PadUpdate_801018A8(BananaPad *ps);

// src/minigames/banana/game/Banana_BgDestroy_80101E48.c
extern void Banana_BgDestroy_80101E48(BananaBg *obj, s32 flags);

// src/minigames/banana/game/Banana_DancerBounce_80103E5C.c
extern void Banana_DancerBounce_80103E5C(BananaDancer *o);

// src/minigames/banana/game/Banana_DancerDestroy_80102300.c
extern void Banana_DancerDestroy_80102300(BananaDancer *obj, s32 flags);

// src/minigames/banana/game/Banana_DancerLiftFoot_8010415C.c
extern s32 Banana_DancerLiftFoot_8010415C(BananaDancer *o, s32 i, u8 *out);

// src/minigames/banana/game/Banana_DebugTextDestroy_801070B0.c
extern void Banana_DebugTextDestroy_801070B0(BananaDebugText *obj, s32 flags);

// src/minigames/banana/game/Banana_CaptionHighlight_80106A50.c
extern void Banana_CaptionHighlight_80106A50(BananaCaption *self, u16 color);

// src/minigames/banana/game/Banana_DispFlip_80101368.c
extern void Banana_DispFlip_80101368(BananaDisp *disp);

// src/minigames/banana/game/Banana_PadDestroy_801014C0.c
extern void Banana_PadDestroy_801014C0(BananaPad *obj, s32 flags);

// src/minigames/banana/game/Banana_DancerArmUpdate_801046C4.c
extern void Banana_DancerArmUpdate_801046C4(BananaDancer *o, s32 i);

// src/minigames/banana/game/Banana_DispDestroy_80101060.c
extern void Banana_DispDestroy_80101060(BananaDisp *obj, s32 flags);

// src/minigames/banana/game/Banana_DancerJump_80103F58.c
extern u8 Banana_DancerJump_80103F58(BananaDancer *o, u8 flag, u8 *pkt);

// src/minigames/banana/game/Banana_ReadFile_80101D78.c
extern void Banana_ReadFile_80101D78(char *name, void *dst, u32 size);

// src/minigames/banana/game/Banana_DancerArmStart_80104410.c
extern void Banana_DancerArmStart_80104410(BananaDancer *o, s32 i, u8 dst, u8 mode, u8 dur);

// src/minigames/banana/game/Banana_DispCreate_80100FA4.c
extern BananaDisp *Banana_DispCreate_80100FA4(BananaDisp *obj);

// src/minigames/banana/game/Banana_PadSetMainModeWait_80101768.c
extern s32 Banana_PadSetMainModeWait_80101768(BananaPad *obj, s32 a, s32 b, s32 c);

// src/minigames/banana/game/Banana_CaptionBuildGlyphs_80106DF0.c
extern void Banana_CaptionBuildGlyphs_80106DF0(BananaCaption *o);

// src/minigames/banana/game/Banana_PadCreate_80101450.c
extern BananaPad *Banana_PadCreate_80101450(BananaPad *obj);

// src/minigames/banana/game/Banana_DancerAnimate_801042A8.c
extern void Banana_DancerAnimate_801042A8(BananaDancer *obj);

// src/minigames/banana/game/Banana_PadCheckPort_801015A4.c
extern void Banana_PadCheckPort_801015A4(BananaPad *o, s32 i);

// src/minigames/banana/game/Banana_DancerControl_80102C50.c
extern void Banana_DancerControl_80102C50(BananaDancer *o, BananaPad *pad);

// src/minigames/banana/game/Banana_DancerArmInput_80103064.c
extern void Banana_DancerArmInput_80103064(BananaDancer *o, BananaPad *pad, s32 idx, s32 x, s32 y, s32 unused, s32 ang);

// src/minigames/banana/game/Banana_DancerInit_80102334.c
extern void Banana_DancerInit_80102334(BananaDancer *o, s32 x, s32 y);

// src/minigames/banana/game/Banana_BgInit_80101E7C.c
extern void Banana_BgInit_80101E7C(BananaBg *o);

// Globals other files use too. One defined in C is defined in the file that owns it; the rest live in the image's disassembly.
extern BananaVtableSlot D_80100000_dispVtable[];
extern BananaVtableSlot D_80100010_padVtable[];
extern BananaVtableSlot D_80100068_bgVtable[];
extern BananaVtableSlot D_801000B8_dancerVtable[];
extern BananaVtableSlot D_801001A8_debugTextVtable[];
extern s8 D_80115E0C_bobTable[];
extern u8 D_80118CC8_bobFrame;

// The C++ runtime's operator delete: the Destroy functions free their objects with it.
#ifndef DECLARES___builtin_delete
extern void __builtin_delete(void *);
#endif

// BananaDancer.move (Banana_DancerSetMove_80104234): in the game, moves 1, 2, 3 lifted the left foot, lifted the right
// foot and jumped (seen in game; foot 0 / foot 1 are the foot0 / foot1 fields).
#define BANANA_MOVE_LIFT_FOOT0 1
#define BANANA_MOVE_LIFT_FOOT1 2
#define BANANA_MOVE_JUMP 3

// BananaGameHi.match[] bits, printed by the retail debug overlay as "MOVE" (& 4) and "POS" (& 1) with OK / NG
// (Banana_GameDrawDebug, docs/banana.md). Bit 0x2 stays a number.
#define BANANA_MATCH_POS 0x1
#define BANANA_MATCH_MOVE 0x4

// BananaArmInput.state / prev: state 1 is the shake (in the game, the pom-pom jitters when the shake timer runs out).
// Seen in game with the left stick driven: moved off centre it goes to 4, and while it is turned round in a circle the
// state is 3 for clockwise turns (right, down, left, up; raw y 0 = up) and 2 for counter-clockwise ones; held still it
// shakes (1) and returns to 0 (IDLE).
#define BANANA_ARM_INPUT_IDLE 0
#define BANANA_ARM_INPUT_SHAKE 1
#define BANANA_ARM_INPUT_TURN_CCW 2
#define BANANA_ARM_INPUT_TURN_CW 3
#define BANANA_ARM_INPUT_MOVE 4

// BananaGameHi.subState in Banana_GamePlay_8010572C: 1 picks a pattern, 2 drives dancers 0 and 1 through it, 3 sets up
// the pad turn and 4 scores the player's dancer step by step with Banana_GameScoreStep_80105DC0 (from the code; 0 runs
// case 1's code). Seen in game with no pad input: 1 and 3 last 1 VSync each, 2 and 4 192 VSyncs each (four steps,
// stepIndex 0-3, 48 VSyncs apart), in the order 4, 1, 2, 3, 4, 1, 2, ...; the sum rose only at the end of a step of 4,
// matching the debug overlay's "SUM:".
#define BANANA_PLAY_PICK_PATTERN 1
#define BANANA_PLAY_SHOW_STEPS 2
#define BANANA_PLAY_START_TURN 3
#define BANANA_PLAY_PLAYER_TURN 4

// The dancers' moves in MINI3. MINI3 updates once per VSync (bobFrame steps by one a VSync, back to 0 as each show and
// turn begins). Seen in RAM in a scene saved with MINI3 started by hand (main's file table pointed at MINI3.EXE) and
// given stand-in textures by a patched Banana_ReadFile (the disc has none of its TIM files), with BananaGameHi.level
// written 2 by hand once at the start and the player's buttons word written by hand at Banana_DancerControl_80102C50's
// entry on each call for three short spans (L1, then R1, then L1 | R1); no other input. The dancers' look is the
// stand-ins'. BananaFootLift.mode: L1 gave the player's lift 0 START for 1 VSync, STEP for 21 and IDLE again (R1 the
// same on lift 1); the lift's table runs only in STEP (Banana_DancerLiftFoot_8010415C, from the code).
#define BANANA_LIFT_IDLE 0
#define BANANA_LIFT_START 1
#define BANANA_LIFT_STEP 2
// BananaDancer.jumpMode: L1 | R1 held set both lifts to START for 1 VSync, then the jump START for 1 VSync and RUN for
// 36, then IDLE; the CPU dancers' jump step went to RUN on the step's first VSync for 37 VSyncs (the step's set and
// first update fall in one VSync).
#define BANANA_JUMP_IDLE 0
#define BANANA_JUMP_START 1
#define BANANA_JUMP_RUN 2
// BananaDancer.bounceState: after the player's jump WAIT for 20 VSyncs, then BOB from the VSync bobFrame read 0; the
// bob offsets are added only in BOB, and the bob does not run while a jump is set (from the code: the CPU dancers
// stayed in WAIT through their jump steps).
#define BANANA_BOUNCE_WAIT 0
#define BANANA_BOUNCE_BOB 2
// BananaArmMove.state, on the CPU dancers: LINE for 9 VSyncs after a step whose arm mode is HOLD or MOVE (duration 10),
// TURN for 29 after TURN_CCW or TURN_CW, then IDLE. LINE moves posX / posY in a straight line (or keeps them, for
// HOLD), TURN by a turning angle (Banana_DancerArmMove_80104F30 / _ArmRotate_80104DD4, from the code).
#define BANANA_ARM_MOVE_IDLE 0
#define BANANA_ARM_MOVE_LINE 1
#define BANANA_ARM_MOVE_TURN 2
// BananaDanceArm.mode, a pattern step's pom-pom move. On the CPU dancers (posX / posY, y grows downward): HOLD kept the
// pom-pom where the step before left it (it moves to the target in a line like MOVE if they differ, from the code);
// MOVE moved it in a line to the target pose, (0, 0) to (0, -91) in 10 VSyncs; TURN_CCW turned it counter-clockwise on
// screen (from the top through the left, from the bottom through the right) and TURN_CW clockwise (from the top through
// the right), a full turn when the target was the pose it started from. Scoring (from the code): HOLD passes on the
// right position or a shake, MOVE needs a stick move to a nonzero target, TURN_CCW / TURN_CW need
// BANANA_ARM_INPUT_TURN_CCW / _TURN_CW.
#define BANANA_STEP_ARM_HOLD 0
#define BANANA_STEP_ARM_MOVE 1
#define BANANA_STEP_ARM_TURN_CCW 2
#define BANANA_STEP_ARM_TURN_CW 3
// BananaCaption.mode: REVEAL while the CPU dancers show the steps (glyphs shown 0, 2, 5, 9, 14, one group per beat: the
// count-in's digits drawn white on the black bar, seen in game), HIGHLIGHT in the player's turn (glyphs recoloured 2,
// 5, 9, 14 per beat: the digits turn red from the left, seen in game).
#define BANANA_CAPTION_REVEAL 0
#define BANANA_CAPTION_HIGHLIGHT 1

#endif // BANANA_H
