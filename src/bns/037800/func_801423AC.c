#include "ctx.h"
#include "game.h"

typedef struct Actor {
    /* 0x00 */ char pad00[0x14];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ char pad18[0x0C];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ char pad30[0x30];
    /* 0x60 */ s32 unk60;
    /* 0x64 */ char pad64[0x14];
    /* 0x78 */ s16 unk78;
    /* 0x7A */ s16 unk7A;
    /* 0x7C */ s16 unk7C;
} Actor;

typedef struct SpadCam {
    /* 0x00 */ char pad00[0x0A];
    /* 0x0A */ u16 unk0A;
    /* 0x0C */ char pad0C[0x04];
    /* 0x10 */ s16 unk10;
} SpadCam;

extern Actor *D_800B4E84;
extern Game D_800EC410;
extern SVECTOR D_800F4BF0[3];
extern s32 D_800E7DC0;

extern s32 func_80043420(s32, s32, s32);
extern s32 func_80079858(s32, s32, s32);
extern void func_80014824(s32 *, s32);
extern s32 func_8002FB70(s32);
extern void func_80015524(Actor *, s32);
extern void Model_ProjectVerts_80016A80(Actor *);
extern void Model_Draw_80017CF4(void *, void *, Actor *);

void func_801423AC(void) {
    Actor *p;
    s32 ground;
    s32 saved;
    s32 y;
    s32 lim;

    p = D_800B4E84;
    ground = func_80043420(p->unk24, p->unk28, p->unk2C);
    if (((func_80079858(p->unk24, p->unk28, p->unk2C) & 0xFFFF) >> 12) == 1) {
        y = p->unk28;
        lim = (s16)((SpadCam *)0x1F8003D4)->unk0A - ((SpadCam *)0x1F8003D4)->unk10;
        p->unk28 = ((y - lim) < 0x21) ? (lim + 0x20) : (y - 0xC);
        p->unk78 = p->unk24;
        p->unk7A = p->unk28;
        p->unk7C = p->unk2C;
    } else if (p->unk28 >= ground) {
        p->unk24 = p->unk78;
        p->unk28 = p->unk7A;
        p->unk2C = p->unk7C;
    }
    func_80014824(&p->unk60, p->unk14);
    saved = p->unk28;
    p->unk28 = p->unk28 + (func_8002FB70(D_800EC410.frame << 6) >> 9);
    D_800F4BF0[0].vx = 0;
    D_800F4BF0[0].vy = 0x800;
    D_800F4BF0[0].vz = 0;
    D_800F4BF0[1].vx = 0x400;
    D_800F4BF0[1].vy = 0;
    D_800F4BF0[1].vz = -0x480;
    D_800F4BF0[2].vx = 0x400;
    D_800F4BF0[2].vy = 0;
    D_800F4BF0[2].vz = -0x380;
    func_80015524(p, 1);
    Model_ProjectVerts_80016A80(p);
    Model_Draw_80017CF4(D_800EC410.ot, &D_800E7DC0, p);
    p->unk28 = saved;
}
