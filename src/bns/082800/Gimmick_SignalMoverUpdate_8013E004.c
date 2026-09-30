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

s32 Gimmick_SignalMoverUpdate_8013E004(Arg8013E004 *arg0) {
    RoomObj *ent;
    SpawnEntry *ent2;
    int temp;

    ent = &D_800EC410_game.roomObjs[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        ent2 = &D_800EC410_game.spawnEntries[arg0->unk8];
        temp = ent2->state;
        if (temp == 2) {
            arg0->unk2 = 1;
            ent->flags = (ent->flags & 0xFFF0) | 2;
            EventCam_Start_8004D3BC(2);
            arg0->unk6 = 0;
            D_800EC410_game.freezeFlags = 7;
            arg0->sound = Sound_PlayLooped_800879B8(0, 0xB1);
        }
        break;
    case 1:
        if (ent->unk32 >= arg0->unkC * 2) {
            ent->flags = (ent->flags & 0xFFF0) | 1;
            arg0->unk2 = 2;
            Sound_StopSE_80088144(0xB1, arg0->sound);
            D_800EC410_game.freezeFlags = 0;
        }
        break;
    case 2:
        break;
    }
    return 0;
}
