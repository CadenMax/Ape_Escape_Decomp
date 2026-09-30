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
} Actor;

extern Game D_800EC410_game;
extern void Gimmick_Trigger_8008FD10(s32, Actor *);
extern void EventCam_Start_8004D3BC(s32);

// Like CamOnCount_Update_8009309C, but also triggers entries unkE and unk10, and skips the camera in gameMode 0x13.
s32 Gimmick_CountEventUpdate_80140590(Actor *arg0)
{
    SpawnEntry *elem;
    s16 temp;

    switch (arg0->unk2) {
    case 0:
        elem = &D_800EC410_game.spawnEntries[arg0->unk8];
        if (elem->count > arg0->unkA) {
            if (D_800EC410_game.playerMode == 8) {
                arg0->unk2 = 1;
            }
        }
        break;
    case 1:
        if (D_800EC410_game.playerMode == 0) {
            Gimmick_Trigger_8008FD10(arg0->unkE, arg0);
            Gimmick_Trigger_8008FD10(arg0->unk10, arg0);
            arg0->unk2 = 2;
            if (D_800EC410_game.gameMode != 0x13) {
                temp = arg0->unkC;
                if (temp > 0) {
                    EventCam_Start_8004D3BC(temp - 1);
                }
                D_800EC410_game.freezeFlags = 7;
            }
        }
        break;
    case 2:
        break;
    }
    return 0;
}
