#include "ctx.h"

typedef struct {
    u8 pad[0x250];
} Sub250;

typedef struct {
    s16 v[3];
} Tbl3;

typedef struct {
    u8 pad0[0x234];
    Sub250 sub[3];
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
} Obj;

typedef struct {
    u8 pad[0x64];
    u16 held;                           // port 1 buttons down, PAD_* bits
} PadInfo;

extern Tbl3 D_80118CDC_levelThresholds;
extern void Banana_DancerReset_801026C0(Sub250 *);
extern s32 rand(void);
extern void Banana_DancerSetMove_80104234(Sub250 *, u8);
extern void Banana_DancerStepBounce_80102750(Sub250 *);
extern void Banana_DancerAnimate_801042A8(Sub250 *);
extern void Banana_DancerDraw_80102BCC(Sub250 *, s32);
extern void Banana_BgDraw_80102268(Obj *, s32);

void Banana_GameDemo_80105378(Obj *o, PadInfo *pad, s32 disp) {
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
