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

s32 Gimmick_TriggerCamSEUpdate_8013DC5C(Actor *arg0) {
    s16 temp;
    s32 v;
    SpawnEntry *p;

    temp = arg0->unk8;
    if (temp < 0) {
        return 0;
    }
    switch (arg0->unk2) {
    case 0:
        p = D_800EC410_game.spawnEntries;
        p += temp;
        v = p->state;
        if (v == 1) {
            arg0->unk12 = Sound_PlayLooped_800879B8(0, 0xB9);
            EventCam_Start_8004D3BC(arg0->unkC - 1);
            D_800EC410_game.freezeFlags = 7;
            D_800EC2F8_playerFloorObj = -1;
            arg0->unk2 = v;
            arg0->unk6 = 0;
        }
        break;
    case 1:
        arg0->unk6 += 1;
        if (arg0->unk6 >= 0x3D) {
            Sound_StopSE_80088144(0xB9, arg0->unk12);
            arg0->unk2 = 2;
        }
        break;
    case 2:
        break;
    }
    return 0;
}
