#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Arg;

extern Game D_800EC410_game;
extern s32 D_800EC2C4_playerPosX;
extern void EventCam_Start_8004D3BC(s32);

s32 Gimmick_EnableOnCrossXUpdate_80142EA0(Arg *self) {
    s32 cam;
    SpawnEntry *e;

    if ((self->unk2 == 0) && (D_800EC2C4_playerPosX > 0)) {
        cam = self->unkA;
        self->unk2 = 2;
        self->unk6 = 0;
        if (cam > 0) {
            EventCam_Start_8004D3BC(cam - 1);
            D_800EC410_game.freezeFlags = 5;
        }
        e = D_800EC410_game.spawnEntries + self->unkC;
        e->state = 0;
    }
    return 0;
}
