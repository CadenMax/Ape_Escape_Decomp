#include "ctx.h"
#include "zako.h"

typedef struct Unk8005815CSub {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    SVECTOR unk18;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} Unk8005815CSub;

extern Unk8005815CSub *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

Unk8005815CSub *Zako_AddHitSphere_8005815C(Zako *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    Unk8005815CSub *p;

    p = Collision_AllocShape_80072280();
    if (p != 0) {
        p->unk18 = arg0->dir;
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
