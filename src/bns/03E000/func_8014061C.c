#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct SpawnEntry {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Slot;

typedef struct RoomObj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad[0x38 - 0x10];
} Obj;

extern s32 D_800EC2CC;
extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 func_8014061C(Slot *arg0) {
    Slot *slot;
    Obj *obj;
    s32 idx;
    s32 idx2;

    if (arg0->unk2 == 0 && arg0->unk8 < D_800EC2CC) {
        idx = arg0->unkA;
        arg0->unk2 = 1;
        if (idx >= 0) {
            slot = &D_800EC410.spawnEntries[idx];
            obj = &D_800EC410.roomObjs[slot->unk4];
            if (slot->unk2 == 1) {
                slot->unk2 = 2;
                idx2 = obj->unkE;
                if (idx2 >= 0) {
                    D_800B4E24[idx2].areaMask = 0xFFFF;
                }
            }
        }
    }
    return 0;
}
