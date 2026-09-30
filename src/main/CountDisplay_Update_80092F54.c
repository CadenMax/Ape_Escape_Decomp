#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg80092F54 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Arg80092F54;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern void RoomModel_BindFromTable_80015CE8(void *arg0, s32 arg1);

s32 CountDisplay_Update_80092F54(Arg80092F54 *arg0) {
    s16 idx;
    s32 count;
    s32 i;
    SpawnEntry *p;

    idx = arg0->unkA;
    if ((idx >= 0) && (arg0->unkC >= 0) && (arg0->unkE >= 0)) {
        p = &D_800EC410_game.spawnEntries[idx];
        count = p->count;
        for (i = 0; i < arg0->unk8; i++) {
            if (i < count) {
                RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[arg0->unkC + i], arg0->unkE);
            }
        }
    }
    return 0;
}
