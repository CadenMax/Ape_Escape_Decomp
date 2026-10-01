#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Obj8013EB94 {
    u8 pad0[2];
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[2];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad10[4];
    s16 unk14;
} Obj8013EB94;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_PlaySE_800878D0(s32);

s32 Gimmick_PathAppearUpdate_8013EB94(Obj8013EB94 *g) {
    RoomObj *obj;
    SpawnEntry *e;
    s32 state;
    s32 idx;

    obj = &D_800EC410_game.roomObjs[g->unk4];
    switch (g->unk2) {
    case 0:
        if (g->unkA >= 0) {
            e = &D_800EC410_game.spawnEntries[g->unkA];
            state = e->state;
            if (state == 1) {
                g->unk2 = state;
                g->unk6 = 0;
            }
        }
        break;
    case 1:
        g->unk6 = g->unk6 + 1;
        if (g->unk6 >= 0xB) {
            idx = obj->model;
            if (idx >= 0) {
                D_800B4E24_roomModels[idx].areaMask = 0xFFFF;
            }
            obj->flags = (obj->flags & 0xFFF0) | 2;
            g->unk2 = 2;
            if (g->unkE > 0) {
                g->unk14 = Sound_PlayLooped_800879B8(0, 0xB1);
                Sound_PlaySE_800878D0(0x9B);
            }
        }
        break;
    case 2:
        if (obj->unk32 >= g->unkC) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            g->unk2 = 3;
            if (g->unkE > 0) {
                Sound_StopSE_80088144(0xB1, g->unk14);
                Sound_PlaySE_800878D0(0x9B);
            }
        }
        break;
    }
    return 0;
}
