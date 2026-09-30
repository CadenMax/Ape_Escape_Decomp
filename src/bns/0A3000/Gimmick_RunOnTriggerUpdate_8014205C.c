#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg8014205C {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Arg8014205C;

extern Game D_800EC410_game;
extern void EventCam_Start_8004D3BC(s32, Arg8014205C *, s32);

s32 Gimmick_RunOnTriggerUpdate_8014205C(Arg8014205C *arg0) {
    RoomObj *ent;
    SpawnEntry *ent2;
    int temp;

    ent = &D_800EC410_game.roomObjs[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        ent2 = &D_800EC410_game.spawnEntries[arg0->unk8];
        temp = ent2->state;
        if (temp == 1) {
            arg0->unk2 = temp;
            ent->flags = (ent->flags & 0xFFF0) | 2;
            EventCam_Start_8004D3BC(0, arg0, 1);
            D_800EC410_game.freezeFlags = 7;
        }
        break;
    case 1:
        if (ent->unk32 >= arg0->unkC * 2) {
            ent->flags = (ent->flags & 0xFFF0) | 1;
            arg0->unk2 = 2;
        }
        break;
    case 2:
        break;
    }
    return 0;
}
