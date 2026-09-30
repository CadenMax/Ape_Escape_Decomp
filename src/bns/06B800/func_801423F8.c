#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    char pad0[2];
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    char padA[4];
    s16 unkE;
} Actor;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;
extern s32 D_800EC2CC;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s32 func_801426D4(RoomObj *, s16 *);

s32 func_801423F8(Actor *arg0) {
    RoomObj *entry;

    entry = &D_800EC410.roomObjs[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        if (func_801426D4(entry, &arg0->unkE) != 0) {
            arg0->unk2 = 1;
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
            if (arg0->unk2 == 5) {
                arg0->unk2 = 6;
            } else {
                arg0->unk2 = 2;
            }
            if (entry->model < 0) {
                break;
            }
            D_800B4E24[entry->model].areaMask = 0;
        } else {
            entry->y -= 0x40;
            arg0->unk8 += 0x2000 / (entry->sizeY / 64);
            if (arg0->unk8 > 0x2000) {
                arg0->unk8 = 0x2000;
            }
        }
        goto update;
    case 2:
        if (func_801426D4(entry, &arg0->unkE) == 0) {
            if (entry->model >= 0) {
                D_800B4E24[entry->model].areaMask = 0xFFFF;
            }
            arg0->unk2 = 3;
        }
        break;
    case 3:
        if (arg0->unk6 == entry->sizeY) {
            Sound_PlaySEAt_80087AF8(0xAD, entry);
        }
        arg0->unk6 -= 0x40;
        if (arg0->unk6 < 0) {
            arg0->unk6 = 0;
            if (entry->z < D_800EC2CC) {
                arg0->unk2 = 4;
            } else {
                arg0->unk2 = 0;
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
            D_800B4E24[entry->model].unk18 = arg0->unk8;
        }
        break;
    case 4:
    case 6:
        break;
    }
    return 0;
}
