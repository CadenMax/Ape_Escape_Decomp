#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    u16 unkE;
    s16 unk10;
} Actor;

extern RoomModel *D_800B4E24_roomModels;
extern Game D_800EC410_game;

s32 Gimmick_RiseAndHideUpdate_8013D210(Actor *actor) {
    SpawnEntry *entry;
    s16 state;
    s32 next;
    s32 unused[2];

    entry = &D_800EC410_game.spawnEntries[actor->unk8];
    state = actor->unk2;
    if (state != 1) {
        if (state < 2) {
            if (state == 0) {
                next = entry->state;
                if (next == 1) {
                    actor->unk2 = next;
                    actor->unk6 = 0;
                    actor->unkA = (u16)D_800B4E24_roomModels[actor->unkC].posY;
                }
            }
        }
    } else {
        actor->unk6 = actor->unk6 + actor->unkE;
        if (actor->unk10 < (s16)actor->unk6) {
            actor->unk2 = 2;
            if (actor->unkC >= 0) {
                D_800B4E24_roomModels[actor->unkC].areaMask = 0;
            }
        }
        D_800B4E24_roomModels[actor->unkC].posY = actor->unkA + actor->unk6;
    }
    return 0;
}
