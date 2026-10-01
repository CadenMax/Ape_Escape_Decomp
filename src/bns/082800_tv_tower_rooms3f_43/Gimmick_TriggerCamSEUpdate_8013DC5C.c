#include "ctx.h"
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
} Actor;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;

extern s16 Sound_PlayLooped_800879B8(s32 arg0, s32 arg1);
extern void EventCam_Start_8004D3BC(s32 arg0);
extern void Sound_StopSE_80088144(s32 arg0, s32 arg1);

s32 Gimmick_TriggerCamSEUpdate_8013DC5C(Actor *g) {
    s16 slot;
    s32 state;
    SpawnEntry *e;

    slot = g->unk8;
    if (slot < 0) {
        return 0;
    }
    switch (g->unk2) {
    case 0:
        e = D_800EC410_game.spawnEntries;
        e += slot;
        state = e->state;
        if (state == 1) {
            g->unk12 = Sound_PlayLooped_800879B8(0, 0xB9);
            EventCam_Start_8004D3BC(g->unkC - 1);
            D_800EC410_game.freezeFlags = 7;
            D_800EC2F8_playerFloorObj = -1;
            g->unk2 = state;
            g->unk6 = 0;
        }
        break;
    case 1:
        g->unk6 += 1;
        if (g->unk6 >= 0x3D) {
            Sound_StopSE_80088144(0xB9, g->unk12);
            g->unk2 = 2;
        }
        break;
    case 2:
        break;
    }
    return 0;
}
