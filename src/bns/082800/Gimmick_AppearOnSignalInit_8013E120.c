#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct ArgStruct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} ArgStruct;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 Gimmick_AppearOnSignalInit_8013E120(ArgStruct *arg0) {
    RoomObj *obj;
    SpawnEntry *ent;
    int i;
    int j;
    int k;

    obj = &D_800EC410.roomObjs[arg0->unk4];
    ent = &D_800EC410.spawnEntries[arg0->unk8];
    if (ent->state != 0) {
        arg0->unk2 = 1;
        if (obj->flags & 0x8000) {
            i = obj->model;
            if (i >= 0) {
                D_800B4E24[i].areaMask = 0;
            }
        } else {
            obj->flags &= 0x7FFF;
            j = obj->model;
            if (j >= 0) {
                D_800B4E24[j].areaMask = 0xFFFF;
            }
        }
    } else {
        arg0->unk2 = 0;
        obj->flags |= 0x8000;
        k = obj->model;
        if (k >= 0) {
            D_800B4E24[k].areaMask = 0;
        }
    }
    arg0->unk6 = 0;
    return 0;
}
