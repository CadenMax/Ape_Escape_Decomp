#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct UnkB {
    u8 unk00[0x16];
    s16 unk16;
} UnkB;

typedef struct Actor {
    u8 unk00[2];
    s16 unk02;
    u8 unk04[4];
    s16 unk08;
    s16 unk0A;
} Actor;

extern Game D_800EC410_game;
extern void Camera_DisableAllZones_8004BD2C(void);

s32 Gimmick_CamZonesOffUpdate_8013DEB4(Actor *p) {
    UnkB *e;

    switch (p->unk02) {
    case 0:
        e = (UnkB *)((u8 *)D_800EC410_game.spawnEntries + p->unk08 * 0x18);
        if (e->unk16 >= p->unk0A) {
            if (D_800EC410_game.playerMode == 8) {
                p->unk02 = 1;
            }
        }
        break;
    case 1:
        if (D_800EC410_game.playerMode == 0) {
            p->unk02 = 2;
            Camera_DisableAllZones_8004BD2C();
        }
        break;
    case 2:
        break;
    }
    return 0;
}
