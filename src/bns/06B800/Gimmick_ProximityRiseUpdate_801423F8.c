#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern s32 D_800EC2CC_playerPosZ;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s32 Gimmick_PlayerNearBase_801426D4(RoomObj *, s16 *);

s32 Gimmick_ProximityRiseUpdate_801423F8(SpawnEntry *arg0) {
    RoomObj *entry;

    entry = &D_800EC410_game.roomObjs[arg0->roomObj];
    switch (arg0->state) {
    case 0:
        if (Gimmick_PlayerNearBase_801426D4(entry, &arg0->unkE) != 0) {
            arg0->state = 1;
            arg0->unk6 = 0;
        }
        break;
    case 1:
    case 5:
        if (arg0->unk6 == 0) {
            Sound_PlaySEAt_80087AF8(0xAD, entry);
        }
        arg0->unk6 += 0x40;
        if (entry->sizeY < arg0->unk6) {
            arg0->unk6 = entry->sizeY;
            arg0->unk8 = 0x2000;
            if (arg0->state == 5) {
                arg0->state = 6;
            } else {
                arg0->state = 2;
            }
            if (entry->model < 0) {
                break;
            }
            D_800B4E24_roomModels[entry->model].areaMask = 0;
        } else {
            entry->y -= 0x40;
            arg0->unk8 += 0x2000 / (entry->sizeY / 64);
            if (arg0->unk8 > 0x2000) {
                arg0->unk8 = 0x2000;
            }
        }
        goto update;
    case 2:
        if (Gimmick_PlayerNearBase_801426D4(entry, &arg0->unkE) == 0) {
            if (entry->model >= 0) {
                D_800B4E24_roomModels[entry->model].areaMask = 0xFFFF;
            }
            arg0->state = 3;
        }
        break;
    case 3:
        if (arg0->unk6 == entry->sizeY) {
            Sound_PlaySEAt_80087AF8(0xAD, entry);
        }
        arg0->unk6 -= 0x40;
        if (arg0->unk6 < 0) {
            arg0->unk6 = 0;
            if (entry->z < D_800EC2CC_playerPosZ) {
                arg0->state = 4;
            } else {
                arg0->state = 0;
            }
        } else {
            entry->y += 0x40;
            arg0->unk8 -= 0x2000 / (entry->sizeY / 64);
            if (arg0->unk8 < 0) {
                arg0->unk8 = 0;
            }
        }
    update:
        if (entry->model >= 0) {
            D_800B4E24_roomModels[entry->model].frame = arg0->unk8;
        }
        break;
    case 4:
    case 6:
        break;
    }
    return 0;
}
