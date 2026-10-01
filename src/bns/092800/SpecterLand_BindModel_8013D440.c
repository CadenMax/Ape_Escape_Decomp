#include "ctx.h"
#include "game.h"

typedef struct AnimEntry {
    u8 pad00[0x18]; // 0x00
    s32 unk18; // 0x18
    s32 unk1C; // 0x1C
} AnimEntry;

typedef struct AnimFile {
    u8 pad00[0x8]; // 0x00
    s32 unk08; // 0x08
} AnimFile;

typedef struct AnimObj {
    u8 pad00[0x18]; // 0x00
    void *unk18; // 0x18
} AnimObj;

extern Game D_800EC410_game;
extern void *D_80142240_actorModels[];
extern u16 *D_80142250_actorAnims[];

extern void Model_BindAuto_80015BC0(AnimObj *, void *);

void SpecterLand_BindModel_8013D440(s32 idx, AnimObj *obj, void **arg2) {
    AnimFile *file;
    AnimEntry *table;
    u16 *ptr;
    void *next;

    file = D_800EC410_game.zakoData;
    D_80142240_actorModels[idx] = (u8 *)file + (table = (AnimEntry *)((u8 *)file + file->unk08))[idx].unk18;
    D_80142250_actorAnims[idx] = ptr = (u16 *)((u8 *)D_800EC410_game.zakoData + table[idx].unk1C);
    next = (void *)((u8 *)ptr + 4);
    *arg2 = next;
    obj->unk18 = (void *)((u8 *)next + (*ptr * 4));
    Model_BindAuto_80015BC0(obj, D_80142240_actorModels[idx]);
}
