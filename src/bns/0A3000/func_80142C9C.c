#include "ctx.h"
#include "game.h"

typedef struct SpawnEntry {
    u8 unk0[0x16];
    s16 unk16;
} Elem24;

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

extern Game D_800EC410;

extern void func_8008FD10(s32, Actor *);
extern void EventCam_Start_8004D3BC(s32);

s32 func_80142C9C(Actor *arg0) {
    Elem24 *p;
    s16 temp;

    if (arg0->unk2 != 1) {
        if (arg0->unk2 < 2) {
            if (arg0->unk2 == 0) {
                p = &D_800EC410.spawnEntries[arg0->unk8];
                if (p->unk16 > arg0->unkA) {
                    if (D_800EC410.unk8158 == 8) {
                        arg0->unk2 = 1;
                    }
                }
            }
        }
    } else {
        if (D_800EC410.unk8158 == 0) {
            func_8008FD10(arg0->unkE, arg0);
            func_8008FD10(arg0->unk10, arg0);
            temp = arg0->unkC;
            if (temp > 0) {
                EventCam_Start_8004D3BC(temp - 1);
                D_800EC410.unk8100 = 7;
            }
            arg0->unk2 = 2;
        }
    }
    return 0;
}
