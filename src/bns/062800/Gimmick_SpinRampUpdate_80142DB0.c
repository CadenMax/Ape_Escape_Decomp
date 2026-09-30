#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Anim {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Anim;

extern Game D_800EC410_game;
s32 Gimmick_SpinRampUpdate_80142DB0(Anim *arg0) {
    RoomObj *ent;
    SpawnEntry *sub;
    s32 t;
    s32 u;

    ent = &D_800EC410_game.roomObjs[arg0->unk4];
    switch (arg0->unk2) {
    case 0:
        sub = &D_800EC410_game.spawnEntries[arg0->unk8];
        if (sub->state == 2) {
            arg0->unk2 = 1;
            arg0->unk6 = 0;
            if (arg0->unkA == 2) {
                ent->unk1C = 2;
                ent->unk36 = 0;
                ent->kind |= 0x103;
                ent->flags = (ent->flags & 0xFFF0) | 2;
                t = ent->phase * 2;
                ent->phase = t / 360;
            }
        }
        break;
    case 1:
        arg0->unk6++;
        if (arg0->unkE < arg0->unk6) {
            arg0->unk2 = 2;
            arg0->unk6 = arg0->unkE;
        }
        if (arg0->unkA == 1) {
            ent->unk2E = 360 - (arg0->unk6 * (360 - __builtin_abs(arg0->unkC))) / arg0->unkE;
            if (arg0->unkC < 0) {
                u = ent->unk2E;
                ent->unk2E = -u;
            }
        } else if (arg0->unkA == 2) {
            ent->unk2C = 360 - (arg0->unk6 * (360 - __builtin_abs(arg0->unkC))) / arg0->unkE;
            if (arg0->unkC < 0) {
                u = ent->unk2C;
                ent->unk2C = -u;
            }
        }
        break;
    case 2:
        break;
    }
    return 0;
}
