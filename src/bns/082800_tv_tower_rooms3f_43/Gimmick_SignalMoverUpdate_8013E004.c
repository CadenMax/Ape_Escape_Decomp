#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg8013E004 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[8];
    s16 sound;
} Arg8013E004;

extern Game D_800EC410_game;
extern void EventCam_Start_8004D3BC(s32);
extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);

s32 Gimmick_SignalMoverUpdate_8013E004(Arg8013E004 *g) {
    RoomObj *obj;
    SpawnEntry *e;
    int state;

    obj = &D_800EC410_game.roomObjs[g->unk4];
    switch (g->unk2) {
    case 0:
        e = &D_800EC410_game.spawnEntries[g->unk8];
        state = e->state;
        if (state == 2) {
            g->unk2 = 1;
            obj->flags = (obj->flags & 0xFFF0) | 2;
            EventCam_Start_8004D3BC(2);
            g->unk6 = 0;
            D_800EC410_game.freezeFlags = 7;
            g->sound = Sound_PlayLooped_800879B8(0, 0xB1);
        }
        break;
    case 1:
        if (obj->unk32 >= g->unkC * 2) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            g->unk2 = 2;
            Sound_StopSE_80088144(0xB1, g->sound);
            D_800EC410_game.freezeFlags = 0;
        }
        break;
    case 2:
        break;
    }
    return 0;
}
