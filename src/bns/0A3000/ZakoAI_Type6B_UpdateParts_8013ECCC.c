#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Thing {
    /* 0x00 */ u8 pad00[0x14];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ u8 pad18[0x0C];
    /* 0x24 */ s32 x;
    /* 0x28 */ s32 y;
    /* 0x2C */ s32 z;
    /* 0x30 */ u8 pad30[0x40];
    /* 0x70 */ s16 vx;
    /* 0x72 */ s16 vy;
    /* 0x74 */ s16 vz;
    /* 0x76 */ s16 unk76;
    /* 0x78 */ s16 unk78;
    /* 0x7A */ s16 unk7A;
    /* 0x7C */ s16 rx;
    /* 0x7E */ s16 ry;
    /* 0x80 */ s16 rz;
    /* 0x82 */ s16 flag;
} Thing;

extern Game D_800EC410_game;
extern Thing D_80144688_type6BParts[];
extern s32 D_800E7DC0_projVerts;

extern s32 Obj_IsOffscreen_80051430(s32 *, s32, s32);
extern void func_80030FC0(s16 *, s32);
extern void Model_PoseBones_800157A0(Thing *, s32);
extern void Model_ProjectVerts_80016A80(Thing *);
extern void Model_DrawEnvOrLit_80016EDC(void *, void *, Thing *);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Effect_SpawnSmoke_8006D5A8(SVECTOR *);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type6B_UpdateParts_8013ECCC(Zako *arg0) {
    SVECTOR sp10;
    Thing *base;
    s32 i;

    base = D_80144688_type6BParts;
    for (i = 0; i < 7; i++) {
        Thing *p = &base[i];

        if (p->flag == 0) {
            continue;
        }
        p->x += p->vx;
        p->y += p->vy;
        p->z += p->vz;
        p->vy += 7;
        sp10.vx = p->x;
        sp10.vy = p->y;
        sp10.vz = p->z;
        if (arg0->homeY < p->y) {
            p->flag = 0;
            sp10.vy = arg0->homeY - 0x32;
            Effect_Spawn_80069918(0x102, &sp10);
            Obj_PlaySE_80055424(arg0, 0x6E);
            continue;
        }
        p->rx = (p->rx + p->unk76) % 4096;
        p->ry = (p->ry + p->unk78) % 4096;
        p->rz = (p->rz + p->unk7A) % 4096;
        if (Obj_IsOffscreen_80051430(&p->x, 0, 0) == 0) {
            func_80030FC0(&p->rx, p->unk14);
            Model_PoseBones_800157A0(p, 3);
            Model_ProjectVerts_80016A80(p);
            Model_DrawEnvOrLit_80016EDC(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, p);
            Effect_Spawn_80069918(7, &sp10);
            Effect_SpawnSmoke_8006D5A8(&sp10);
        }
    }
}
