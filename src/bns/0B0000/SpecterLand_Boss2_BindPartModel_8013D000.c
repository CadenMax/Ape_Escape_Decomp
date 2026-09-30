#include "ctx.h"
#include "game.h"

typedef struct AnimHdr {
    /* 0x00 */ s8 pad0[8];
    /* 0x08 */ s32 unk8;
} AnimHdr;

typedef struct AnimEntry {
    /* 0x00 */ s8 pad0[0x18];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
} AnimEntry;

typedef struct AnimTarget {
    /* 0x00 */ s8 pad0[0x18];
    /* 0x18 */ u32 *unk18;
} AnimTarget;

extern Game D_800EC410_game;
extern void *D_80144410_partModels[];
extern u16 *D_80144438_partAnims[];

extern void Model_BindAuto_80015BC0(AnimTarget *, void *);

void SpecterLand_Boss2_BindPartModel_8013D000(s32 idx, AnimTarget *mdl, u32 **outAnim) {
    AnimEntry *tbl;
    u16 **dst;
    u16 *p;
    u32 *q;

    tbl = (AnimEntry *)((u8 *)D_800EC410_game.zakoData + ((AnimHdr *)D_800EC410_game.zakoData)->unk8);
    D_80144410_partModels[idx] = (void *)((u8 *)D_800EC410_game.zakoData + tbl[idx].unk18);
    dst = &D_80144438_partAnims[idx];
    p = (u16 *)((u8 *)D_800EC410_game.zakoData + tbl[idx].unk1C);
    q = (u32 *)(p + 2);
    *dst = p;
    *outAnim = q;
    mdl->unk18 = q + *p;
    Model_BindAuto_80015BC0(mdl, D_80144410_partModels[idx]);
}
