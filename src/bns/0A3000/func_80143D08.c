#include "ctx.h"

typedef struct Entry {
    s16 unk0;
    s16 unk2;
    s8 pad4[0x14];
} Entry;

typedef struct Globals {
    s8 pad0[0x100];
    s32 unk100;
    s8 pad104[0x124];
    Entry *unk228;
} Globals;

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Actor;

extern u8 D_800EC410[];
extern void EventCam_Start_8004D3BC(s32, Actor *);

s32 func_80143D08(Actor *arg0) {
    Globals *g;
    Entry *e;
    u8 *p;

    if (arg0->unk2 == 0) {
        p = D_800EC410;
        g = (Globals *)(p + 0x8000);
        e = g->unk228;
        e += arg0->unk8;
        if (e->unk2 == 1) {
            arg0->unk2 = 1;
            EventCam_Start_8004D3BC(0, arg0);
            g->unk100 = 7;
        }
    }
    return 0;
}
