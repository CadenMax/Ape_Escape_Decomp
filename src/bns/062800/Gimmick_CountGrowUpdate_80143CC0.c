#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct SoundObj {
    s16 unk0;
    s16 state;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} SoundObj;

extern Game D_800EC410_game;

extern s16 Sound_PlayLooped_800879B8(s32 a, s32 b);
extern void Sound_SetSEPosVolume_80087C0C(s32 a, s32 b, s32 c, RoomObj *d);
extern void Sound_StopSE_80088144(s32 a, s32 b);
extern void TrickCastle_CountGrowApply_80143E94(RoomObj *a, SoundObj *b);

s32 Gimmick_CountGrowUpdate_80143CC0(SoundObj *arg0, s32 arg1) {
    s32 var_a1;
    RoomObj *sp;
    SpawnEntry *ent;

    var_a1 = arg1;
    sp = &D_800EC410_game.roomObjs[arg0->unk4];
    if (arg0->unkA >= 0) {
        ent = &D_800EC410_game.spawnEntries[arg0->unkA];
        var_a1 = ent->count;
    }

    switch (arg0->state) {
    case 0:
        if (var_a1 < arg0->unk6) {
            arg0->state = 2;
        } else {
            arg0->unk6 = var_a1;
            if (var_a1 >= 0x1000) {
                arg0->unk6 = 0x1000;
                arg0->state = 1;
                arg0->unk12 = arg0->unkC;
            }
        }
        break;
    case 1:
        if (--arg0->unk12 < 0) {
            arg0->state = 2;
        }
        break;
    case 2:
        arg0->unk6 -= arg0->unkE;
        if (arg0->unk6 < var_a1) {
            arg0->unk6 = var_a1;
            arg0->state = 0;
        } else if (arg0->unk6 < arg0->unk10) {
            arg0->unk6 = arg0->unk10;
            arg0->state = 0;
        }
        break;
    }

    if (arg0->unk6 != arg0->unk10) {
        if (arg0->unk14 < 0) {
            arg0->unk14 = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, arg0->unk14, 0x1800, sp);
        }
    } else if (arg0->unk14 >= 0) {
        Sound_StopSE_80088144(0x7F, arg0->unk14);
        arg0->unk14 = -1;
    }
    TrickCastle_CountGrowApply_80143E94(sp, arg0);
    return 0;
}
