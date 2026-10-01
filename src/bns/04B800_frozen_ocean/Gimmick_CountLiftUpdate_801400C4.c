#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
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
} Ctrl;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern s16 D_80141B3C_countLiftSe;

extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, void *);
extern void Sound_StopSE_80088144(s32, s32);

s32 Gimmick_CountLiftUpdate_801400C4(Ctrl *p) {
    RoomObj *sp;
    SpawnEntry *ep;
    s32 val;
    s32 idx;
    u16 t;

    val = 0;
    sp = &D_800EC410_game.roomObjs[p->unk4];
    if (p->unk8 >= 0) {
        ep = &D_800EC410_game.spawnEntries[p->unk8];
        val = ep->count;
    }

    switch (p->unk2) {
    case 0:
        t = p->unk12;
        if (val < p->unk12) {
            p->unk2 = 2;
            p->unk12 = t - p->unkE;
        } else {
            p->unk12 = val;
            if (val < p->unkA) {
                break;
            }
            p->unk12 = p->unkA;
            p->unk2 = 1;
            p->unk6 = p->unkC;
        }
        break;
    case 1:
        p->unk6--;
        if (p->unk6 < 0) {
            p->unk2 = 2;
        }
        break;
    case 2:
        p->unk12 -= p->unkE;
        if (p->unk12 < val) {
            p->unk12 = val;
            if (val < p->unkA) {
                p->unk2 = 0;
                break;
            }
            p->unk12 = p->unkA;
            p->unk2 = 1;
            p->unk6 = p->unkC;
        } else if (p->unk12 < 0) {
            p->unk12 = 0;
            p->unk2 = 0;
        }
        break;
    }

    if (p->unk12 > 0) {
        if (D_80141B3C_countLiftSe < 0) {
            D_80141B3C_countLiftSe = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, D_80141B3C_countLiftSe, 0x2000, sp);
        }
    } else if (D_80141B3C_countLiftSe >= 0) {
        Sound_StopSE_80088144(0x7F, D_80141B3C_countLiftSe);
        D_80141B3C_countLiftSe = -1;
    }

    sp->y = p->unk14 + p->unk10 * p->unk12;
    idx = sp->model;
    sp->baseY = p->unk14 + p->unk10 * p->unk12;
    sp->phase = 0;
    if (idx >= 0) {
        D_800B4E24_roomModels[idx].posY = p->unk14 + p->unk10 * p->unk12;
    }
    if (p->unk16 >= 0) {
        ep = &D_800EC410_game.spawnEntries[p->unk16];
        idx = ep->unkC;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].posY = ep->unk8 + p->unk10 * p->unk12;
        }
    }
    return 0;
}
