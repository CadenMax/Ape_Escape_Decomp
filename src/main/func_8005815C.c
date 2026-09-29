#include "ctx.h"

typedef struct Vec8 {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

typedef struct Struct8005815C {
    char unk00[0x60];
    Vec8 unk60;
} Struct8005815C;

typedef struct Unk8005815CSub {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    Vec8 unk18;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} Unk8005815CSub;

extern Unk8005815CSub *func_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

Unk8005815CSub *func_8005815C(Struct8005815C *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    Unk8005815CSub *p;

    p = func_80072280();
    if (p != 0) {
        p->unk18 = arg0->unk60;
        p->unk0 = arg2;
        p->unk4 = arg3;
        p->unk8 = arg4;
        p->unk20 = arg1;
        p->unk22 = 0;
        p->unk24 = arg5;
        p->unk26 = arg6;
        Collision_Set_80071EA4(6, p, arg0);
    }
    return p;
}
