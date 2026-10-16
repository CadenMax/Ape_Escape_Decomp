#include "ctx.h"
#include "game.h"

typedef struct AnimEntry {
    u8 pad00[0x18]; // 0x00
    s32 modelOfs;                       // .ZED offset of this entry's model data
    s32 animOfs;                        // .ZED offset of this entry's animation block (u16 count, then {start, end})
} AnimEntry;

typedef struct AnimFile {
    u8 pad00[0x8]; // 0x00
    s32 spawnsOfs;                      // .ZED header: file offset of the spawn entries
} AnimFile;

typedef struct AnimObj {
    u8 pad00[0x18]; // 0x00
    void *animData;                     // animation data past the {start, end} table
} AnimObj;

extern Game D_800EC410_game;
extern void *D_80142240_actorModels[];
extern u16 *D_80142250_actorAnims[];

extern void Model_BindAuto_80015BC0(AnimObj *, void *);

void SpecterLand_BindModel_8013D440(s32 idx, AnimObj *obj, void **anims) {
    AnimFile *file;
    AnimEntry *table;
    u16 *ptr;
    void *next;

    file = D_800EC410_game.zakoData;
    D_80142240_actorModels[idx] = (u8 *)file + (table = (AnimEntry *)((u8 *)file + file->spawnsOfs))[idx].modelOfs;
    D_80142250_actorAnims[idx] = ptr = (u16 *)((u8 *)D_800EC410_game.zakoData + table[idx].animOfs);
    next = (void *)((u8 *)ptr + 4);
    *anims = next;
    obj->animData = (void *)((u8 *)next + (*ptr * 4));
    Model_BindAuto_80015BC0(obj, D_80142240_actorModels[idx]);
}
