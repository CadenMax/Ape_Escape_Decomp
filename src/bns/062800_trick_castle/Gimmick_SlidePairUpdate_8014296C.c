#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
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
} Actor;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_PlaySE_800878D0(s32);

s32 Gimmick_SlidePairUpdate_8014296C(Actor *p) {
    RoomObj *ent;
    SpawnEntry *sb;
    s32 state;
    s32 lim;
    s32 idx;
    s32 idx2;
    s16 pos;
    s16 pos2;

    ent = &D_800EC410_game.roomObjs[p->unk4];

    switch (p->unk2) {
    case 0:
        sb = &D_800EC410_game.spawnEntries[p->unk8];
        state = sb->state;
        if (state == 1) {
            p->unk2 = state;
            p->unk6 = 0;
            p->unk14 = Sound_PlayLooped_800879B8(0, 0x7F);
        }
        break;
    case 1:
        lim = p->unkA;
        p->unk6 = p->unk6 + 1;
        if (lim < p->unk6) {
            p->unk2 = 2;
            p->unk6 = 0;
            Sound_StopSE_80088144(0x7F, p->unk14);
            Sound_PlaySE_800878D0(0x6B);
            ent->z = ent->baseZ + p->unkC;
            ent->baseZ = ent->z;
            ent = &D_800EC410_game.roomObjs[p->unk4 + 1];
            pos = ent->baseZ + p->unkC;
            idx = ent->model;
            ent->z = pos;
            if (idx >= 0) {
                D_800B4E24_roomModels[idx].posZ = pos;
            }
            ent->baseZ = ent->z;
        } else {
            ent->z = ent->baseZ + p->unk6 * p->unkC / lim;
            ent = &D_800EC410_game.roomObjs[p->unk4 + 1];
            pos2 = ent->baseZ + p->unk6 * p->unkC / p->unkA;
            idx2 = ent->model;
            ent->z = pos2;
            if (idx2 >= 0) {
                D_800B4E24_roomModels[idx2].posZ = pos2;
            }
        }
        break;
    case 2:
        p->unk6 = p->unk6 + 1;
        if (p->unk10 < p->unk6) {
            p->unk2 = 3;
            p->unk6 = p->unk10;
        }
        ent->unk2E = 0x168 - p->unk6 * (0x168 - p->unkE) / p->unk10;
        ent = &D_800EC410_game.roomObjs[p->unk4 + 1];
        ent->unk2E = 0x168 - p->unk6 * (0x168 - p->unkE) / p->unk10;
        break;
    }
    return 0;
}
