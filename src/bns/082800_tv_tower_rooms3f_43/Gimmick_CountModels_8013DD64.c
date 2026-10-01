#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Unk8013DD64_Obj {
    char pad0[8];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Unk8013DD64_Obj;

extern Game D_800EC410_game;
extern u8 *D_800B4E24_roomModels;
extern void RoomModel_BindFromTable_80015CE8(void *, s16);

s32 Gimmick_CountModels_8013DD64(Unk8013DD64_Obj *obj) {
    s16 idx;
    s32 lim;
    s32 i;
    SpawnEntry *p;

    idx = obj->unkA;
    if ((idx >= 0) && (obj->unkC >= 0) && (obj->unkE >= 0)) {
        p = &D_800EC410_game.spawnEntries[idx];
        lim = p->count;
        for (i = 0; i < obj->unk8; i++) {
            if (i < lim - obj->unk10) {
                RoomModel_BindFromTable_80015CE8(D_800B4E24_roomModels + ((obj->unkC + i) << 5), obj->unkE);
            }
        }
    }
    return 0;
}
