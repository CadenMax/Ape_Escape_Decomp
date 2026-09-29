#include "ctx.h"

typedef struct Ctl {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Ctl;

typedef struct Ent {
    s16 unk0[4];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10[4];
    u16 unk18;
    s16 unk1A[13];
    s16 unk34;
    s16 unk36;
} Ent;

typedef struct Nd {
    s8 unk0[0x16];
    s16 unk16;
    s8 unk18[4];
    void *unk1C;
} Nd;

typedef struct Ent2 {
    s16 unk0;
    s16 unk2;
    s16 unk4[10];
} Ent2;

typedef struct Glob {
    s8 unk0[0x8100];
    s32 unk8100;
    s8 unk8104[0x110];
    Ent *unk8214;
    s8 unk8218[0x10];
    Ent2 *unk8228;
} Glob;

extern Glob D_800EC410;
extern Nd *D_800B4E24;

extern void Sound_PlaySE_800878D0(s32);
extern void EventCam_Start_8004D3BC(s32);
extern void func_800147F0(SVECTOR *, void *);

s32 func_801421E4(Ctl *arg0) {
    SVECTOR sp10;
    Ent *e;
    Ent2 *p;

    e = &D_800EC410.unk8214[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        if (arg0->unk8 >= 0) {
            p = &D_800EC410.unk8228[arg0->unk8];
            if (p->unk2 == 1) {
                arg0->unk2 = 1;
                arg0->unk6 = 0;
                Sound_PlaySE_800878D0(0xAA);
                EventCam_Start_8004D3BC(0);
                D_800EC410.unk8100 = 7;
            }
        }
        break;
    case 1:
        arg0->unk6++;
        if (arg0->unk6 >= arg0->unkC) {
            if (e->unkE >= 0) {
                D_800B4E24[e->unkE].unk16 = 0;
            }
            e->unk18 |= 0x8000;
            arg0->unk2 = 2;
        } else {
            sp10.vz = 0x1000;
            sp10.vx = 0x1000;
            sp10.vy = ((arg0->unkC - arg0->unk6) << 12) / arg0->unkC;
            e->unk8 = (e->unk34 * (arg0->unkC - arg0->unk6)) / arg0->unkC;
            if (e->unkE >= 0) {
                func_800147F0(&sp10, D_800B4E24[e->unkE].unk1C);
            }
        }
        break;
    case 2:
        break;
    }
    return 0;
}
