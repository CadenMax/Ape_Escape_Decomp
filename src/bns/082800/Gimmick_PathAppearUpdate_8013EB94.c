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

s32 Gimmick_PathAppearUpdate_8013EB94(Obj8013EB94 *arg0) {
    RoomObj *ent;
    SpawnEntry *ent2;
    s32 state;
    s32 idx;

    ent = &D_800EC410_game.roomObjs[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        if (arg0->unkA >= 0) {
            ent2 = &D_800EC410_game.spawnEntries[arg0->unkA];
            state = ent2->state;
            if (state == 1) {
                arg0->unk2 = state;
                arg0->unk6 = 0;
            }
        }
        break;
    case 1:
        arg0->unk6 = arg0->unk6 + 1;
        if (arg0->unk6 >= 0xB) {
            idx = ent->model;
            if (idx >= 0) {
                D_800B4E24_roomModels[idx].areaMask = 0xFFFF;
            }
            ent->flags = (ent->flags & 0xFFF0) | 2;
            arg0->unk2 = 2;
            if (arg0->unkE > 0) {
                arg0->unk14 = Sound_PlayLooped_800879B8(0, 0xB1);
                Sound_PlaySE_800878D0(0x9B);
            }
        }
        break;
    case 2:
        if (ent->unk32 >= arg0->unkC) {
            ent->flags = (ent->flags & 0xFFF0) | 1;
            arg0->unk2 = 3;
            if (arg0->unkE > 0) {
                Sound_StopSE_80088144(0xB1, arg0->unk14);
                Sound_PlaySE_800878D0(0x9B);
            }
        }
        break;
    }
    return 0;
}
