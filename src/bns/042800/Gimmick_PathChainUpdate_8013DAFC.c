#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Gimmick_PathChainStart_8013DC70(s32, s32);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

s32 Gimmick_PathChainUpdate_8013DAFC(SpawnEntry *arg0) {
    RoomObj *ent;
    s32 idx;

    ent = &D_800EC410_game.roomObjs[arg0->roomObj];
    switch (arg0->state) {
    case 0:
        if (arg0->unkA == 1 && ent->contact >= 0) {
            ent->flags = (ent->flags & 0xFFF0) | 2;
            if (arg0->unk8 == 0) {
                idx = ent->model;
                if (idx >= 0) {
                    D_800B4E24_roomModels[idx].areaMask = 0xFFFF;
                }
            }
            arg0->state = 2;
            if (arg0->unkE >= 0) {
                Gimmick_PathChainStart_8013DC70(arg0->unkE, 1);
            }
        }
        break;
    case 1:
        if (ent->unk32 >= arg0->unkC * 2) {
            arg0->state = 2;
            if (arg0->unkE >= 0) {
                Gimmick_PathChainStart_8013DC70(arg0->unkE, 1);
            }
        }
        break;
    case 2:
        if (ent->unk32 >= arg0->unk10 * 2) {
            ent->flags = (ent->flags & 0xFFF0) | 1;
            if (arg0->unk12 >= 0) {
                Sound_PlaySEAt_80087AF8(arg0->unk12, ent);
            }
            arg0->state = 3;
        }
        break;
    }
    return 0;
}
