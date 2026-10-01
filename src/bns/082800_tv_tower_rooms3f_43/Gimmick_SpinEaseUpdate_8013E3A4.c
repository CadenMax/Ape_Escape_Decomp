#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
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
} StructA;

extern Game D_800EC410_game;
extern void Gimmick_SpinEaseEffects_801426B0(s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_ScaleSEVolume_80087C7C(s32, s32, s32, s32);

s32 Gimmick_SpinEaseUpdate_8013E3A4(StructA *g) {
    RoomObj *obj;
    SpawnEntry *e;
    s16 slot;

    if (g->unk2 != 1) {
        if (g->unk2 < 2) {
            if (g->unk2 == 0) {
                slot = g->unk8;
                e = D_800EC410_game.spawnEntries + slot;
                if (e->state != 0) {
                    g->unk2 = 1;
                    g->unk6 = 0;
                }
                Gimmick_SpinEaseEffects_801426B0(slot);
            }
        }
    } else {
        g->unk6++;
        if (g->unk6 >= 30) {
            g->unk2 = 2;
            Sound_StopSE_80088144(0xB4, g->unk12);
            obj = D_800EC410_game.roomObjs + g->unk4;
            obj->unk2A = g->unkA;
            obj = &D_800EC410_game.roomObjs[g->unk4 + 1];
            obj->unk2A = g->unkA;
        } else {
            Sound_ScaleSEVolume_80087C7C(0xB4, g->unk12, 30 - g->unk6, 30);
            obj = D_800EC410_game.roomObjs + g->unk4;
            obj->unk2A = g->unk14 + (g->unkA - g->unk14) * g->unk6 / 30;
            obj = &D_800EC410_game.roomObjs[g->unk4 + 1];
            obj->unk2A = g->unk16 + (g->unkA - g->unk16) * g->unk6 / 30;
        }
    }
    return 0;
}
