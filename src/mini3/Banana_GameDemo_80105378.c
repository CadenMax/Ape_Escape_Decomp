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
    u8 unk85D4;
    s8 unk85D5;
    u8 pad85D6[0x85DA - 0x85D6];
    u16 unk85DA;
    u8 pad85DC[0x85DF - 0x85DC];
    u8 unk85DF;
    u8 pad85E0[0x85E6 - 0x85E0];
    s16 unk85E6;
    u8 pad85E8[2];
    u8 unk85EA;
} Obj;

typedef struct {
    u8 pad[0x64];
    u16 unk64;
} PadInfo;

extern Tbl3 D_80118CDC_levelThresholds;
extern void Banana_DancerReset_801026C0(Sub250 *);
extern s32 func_80107840(void);
extern void Banana_DancerSetMove_80104234(Sub250 *, u8);
extern void Banana_DancerStepBounce_80102750(Sub250 *);
extern void Banana_DancerAnimate_801042A8(Sub250 *);
extern void Banana_DancerDraw_80102BCC(Sub250 *, s32);
extern void Banana_BgDraw_80102268(Obj *, s32);

void Banana_GameDemo_80105378(Obj *o, PadInfo *pad, s32 arg2) {
    if (pad->unk64 & 0x800) {
        o->unk85D4 = 1;
        o->unk85DF = 0;
        Banana_DancerReset_801026C0(&o->sub[0]);
        Banana_DancerReset_801026C0(&o->sub[1]);
        Banana_DancerReset_801026C0(&o->sub[2]);
    }
    if (--o->unk85D5 < 0) {
        o->unk85D5 = 0x30;
        Banana_DancerSetMove_80104234(&o->sub[0], func_80107840() % 4);
        Banana_DancerSetMove_80104234(&o->sub[1], func_80107840() % 4);
        Banana_DancerSetMove_80104234(&o->sub[2], func_80107840() % 4);
    }
    Banana_DancerStepBounce_80102750(&o->sub[0]);
    Banana_DancerAnimate_801042A8(&o->sub[0]);
    Banana_DancerAnimate_801042A8(&o->sub[1]);
    Banana_DancerAnimate_801042A8(&o->sub[2]);
    Banana_DancerDraw_80102BCC(&o->sub[0], arg2);
    Banana_DancerDraw_80102BCC(&o->sub[1], arg2);
    Banana_DancerDraw_80102BCC(&o->sub[2], arg2);
    Banana_BgDraw_80102268(o, arg2);
}
