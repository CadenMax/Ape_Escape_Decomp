#include "ctx.h"
#include "game.h"
#include "finalget.h"

typedef struct ModelFile {
    s8 pad0[8]; // 0x00
    s32 spawnsOfs;                      // .ZED header: file offset of the spawn entries
} ModelFile;

typedef struct ModelEntry {
    s8 pad0[0x18]; // 0x00
    s32 modelOfs;                       // .ZED offset of this type's model data
    s32 animOfs;                        // .ZED offset of this type's animation block (u16 count, then the {start, end} table)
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

    entries = (ModelEntry *)((u8 *)D_800EC410_game.zakoData + ((ModelFile *)D_800EC410_game.zakoData)->spawnsOfs);
    D_80142330_partModels[idx] = (u8 *)D_800EC410_game.zakoData + entries[idx].modelOfs;
    p334 = &D_80142334_partAnims[idx];
    ptr = (u16 *)((u8 *)D_800EC410_game.zakoData + entries[idx].animOfs);
    *p334 = ptr;
    next = (u8 *)ptr + 4;
    *animOut = (FinalGetAnim *)next;
    self->animData = (u16 *)(next + (*ptr * 4));
    Model_BindAuto_80015BC0(self, D_80142330_partModels[idx]);
}
