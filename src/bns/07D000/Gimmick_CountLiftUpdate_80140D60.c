#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctl {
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
} Ctl;

extern Game D_800EC410_game;

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern s32 Sound_SetSEPosVolume_80087C0C(s32, s32, s32, RoomObj *);
extern s32 Sound_StopSE_80088144(s32, s32);
extern RoomModel *D_800B4E24_roomModels;

// A lift whose height follows another entry's count: y = baseY + unk10 * level, level capped at unkA, held unkC frames, then sinks by unkE per frame.
s32 Gimmick_CountLiftUpdate_80140D60(Ctl *arg0) {
    RoomObj *sp;
    SpawnEntry *pb;
    s32 var_a1;
    u16 temp;

    var_a1 = 0;
    sp = &D_800EC410_game.roomObjs[arg0->unk4];
    if (arg0->unk8 >= 0) {
        pb = &D_800EC410_game.spawnEntries[arg0->unk8];
        var_a1 = pb->count;
    }

    switch (arg0->unk2) {
    case 0:
        temp = arg0->unk12;
        if (var_a1 < arg0->unk12) {
            arg0->unk2 = 2;
            arg0->unk12 = temp - arg0->unkE;
        } else {
            arg0->unk12 = var_a1;
            if (var_a1 >= arg0->unkA) {
                arg0->unk12 = arg0->unkA;
                arg0->unk2 = 1;
                arg0->unk6 = arg0->unkC;
            }
        }
        break;
    case 1:
        arg0->unk6 = arg0->unk6 - 1;
        if (arg0->unk6 < 0) {
            arg0->unk2 = 2;
        }
        break;
    case 2:
        arg0->unk12 = arg0->unk12 - arg0->unkE;
        if (arg0->unk12 < var_a1) {
            arg0->unk12 = var_a1;
            if (var_a1 >= arg0->unkA) {
                arg0->unk12 = arg0->unkA;
                arg0->unk2 = 1;
                arg0->unk6 = arg0->unkC;
            } else {
                arg0->unk2 = 0;
            }
        } else if (arg0->unk12 < 0) {
            arg0->unk12 = 0;
            arg0->unk2 = 0;
        }
        break;
    }

    if (arg0->unk12 > 0) {
        if (arg0->unk16 < 0) {
            arg0->unk16 = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, arg0->unk16, 0x1800, sp);
        }
    } else {
        if (arg0->unk16 >= 0) {
            Sound_StopSE_80088144(0x7F, arg0->unk16);
            arg0->unk16 = -1;
        }
    }
    sp->y = sp->baseY + (u16)arg0->unk10 * (u16)arg0->unk12;
    if (sp->model >= 0) {
        D_800B4E24_roomModels[sp->model].posY = sp->baseY + (u16)arg0->unk10 * (u16)arg0->unk12;
    }
    return 0;
}
