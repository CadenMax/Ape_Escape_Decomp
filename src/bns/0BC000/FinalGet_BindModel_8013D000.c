#include "ctx.h"
#include "game.h"
#include "finalget.h"

typedef struct ModelFile {
    /* 0x00 */ s8 pad0[8];
    /* 0x08 */ s32 unk8;
} ModelFile;

typedef struct ModelEntry {
    /* 0x00 */ s8 pad0[0x18];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
} ModelEntry;

extern Game D_800EC410_game;
extern void *D_80142330_partModels[];
extern u16 *D_80142334_partAnims[];
extern void Model_BindAuto_80015BC0(FinalGetBoss *, void *);

void FinalGet_BindModel_8013D000(s32 idx, FinalGetBoss *self, FinalGetAnim **animOut) {
    ModelEntry *entries;
    u16 **p334;
    u16 *ptr;
    u8 *next;

    entries = (ModelEntry *)((u8 *)D_800EC410_game.zakoData + ((ModelFile *)D_800EC410_game.zakoData)->unk8);
    D_80142330_partModels[idx] = (u8 *)D_800EC410_game.zakoData + entries[idx].unk18;
    p334 = &D_80142334_partAnims[idx];
    ptr = (u16 *)((u8 *)D_800EC410_game.zakoData + entries[idx].unk1C);
    *p334 = ptr;
    next = (u8 *)ptr + 4;
    *animOut = (FinalGetAnim *)next;
    self->animData = (u16 *)(next + (*ptr * 4));
    Model_BindAuto_80015BC0(self, D_80142330_partModels[idx]);
}
