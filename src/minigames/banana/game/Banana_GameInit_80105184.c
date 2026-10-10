#include "ctx.h"

typedef struct {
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
} Hi;

extern void Banana_GameResetPhase_80105268(u8 *);
extern void Banana_BgInit_80101E7C(u8 *);
extern void Banana_DancerInit_80102334(void *, s32, s32);
extern void Banana_DebugTextInit_801070E4(void *, s32, s32, s32, s32);
extern void Banana_CaptionInit_80106648(void *, s32, s32, s32, s32);

void Banana_GameInit_80105184(u8 *obj) {
    Hi *h = (Hi *)(obj + 0x8000);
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
