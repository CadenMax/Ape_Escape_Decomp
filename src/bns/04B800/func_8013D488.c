#include "ctx.h"

typedef struct Particle {
    /* 0x00 */ u8 pad00[0x14];
    /* 0x14 */ void *unk14;
    /* 0x18 */ u8 pad18[0xC];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ u8 pad30[0x40];
    /* 0x70 */ s16 unk70;
    /* 0x72 */ s16 unk72;
    /* 0x74 */ s16 unk74;
    /* 0x76 */ s16 unk76;
    /* 0x78 */ s16 unk78;
    /* 0x7A */ s16 unk7A;
    /* 0x7C */ s16 unk7C;
    /* 0x7E */ s16 unk7E;
    /* 0x80 */ s16 unk80;
    /* 0x82 */ u8 unk82;
    /* 0x83 */ u8 unk83;
} Particle;

typedef struct Obj {
    u8 pad0[0x28];
    s32 unk28;
    u8 pad2C[0x70];
    s16 unk9C;
    u8 pad9E[0x46];
} Obj;

typedef struct BigElem {
    u8 pad[0x4078];
} BigElem;

typedef struct GlobalBlk {
    /* 0x00 */ u8 pad00[0xC];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 pad10[0x70];
    /* 0x80 */ BigElem elems[1];
} GlobalBlk;

extern GlobalBlk D_800EC410;
extern Particle D_80140BC8[16];
extern Obj D_800E6A20_zako[];
extern u8 D_800E7DC0;

extern s32 func_80051430(void *, s32, s32);
extern void func_80030FC0(void *, void *);
extern void Model_PoseBones_800157A0(Particle *, s32);
extern void Model_ProjectVerts_80016A80(Particle *);
extern void func_80016EDC(BigElem *, u8 *, Particle *);

void func_8013D488(void) {
    SVECTOR sp10;
    Particle *base;
    Particle *p;
    Obj *o;
    s32 i;

    base = D_80140BC8;
    for (i = 0; i < 16; i++) {
        p = &base[i];
        if (p->unk83 == 0) {
            continue;
        }
        p->unk83--;
        p->unk24 += p->unk70;
        p->unk28 += p->unk72;
        p->unk2C += p->unk74;
        p->unk72 += 7;
        o = &D_800E6A20_zako[p->unk82];
        if (o->unk9C < p->unk28) {
            {
                s16 v = -(*(volatile s16 *)&p->unk72 / 2);
                s32 w = o->unk28;
                s16 x = p->unk24;
                p->unk72 = v;
                p->unk28 = w;
                sp10.vx = x;
            }
            sp10.vy = p->unk28;
            sp10.vz = p->unk2C;
        }
        p->unk7C = (p->unk7C + p->unk76) % 4096;
        p->unk7E = (p->unk7E + p->unk78) % 4096;
        p->unk80 = (p->unk80 + p->unk7A) % 4096;
        if (func_80051430(&p->unk24, 0, 0) == 0) {
            func_80030FC0(&p->unk7C, p->unk14);
            Model_PoseBones_800157A0(p, 3);
            Model_ProjectVerts_80016A80(p);
            func_80016EDC(&D_800EC410.elems[D_800EC410.unkC], &D_800E7DC0, p);
        }
    }
}
