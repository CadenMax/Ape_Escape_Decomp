#include "ctx.h"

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
    s16 unk14;
    s16 unk16;
} Actor;

typedef struct SubEntry {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} SubEntry;

typedef struct Foo {
    u8 pad0[0x8100];
    s32 unk8100;
    u8 pad8104[0x124];
    SubEntry *unk8228;
} Foo;

extern Foo D_800EC410;

extern void EventCam_Start_8004D3BC(s32);
extern s32 func_800879B8(s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Sound_StopSE_80088144(s32, s32);

s32 func_80141C38(Actor *p) {
    s16 idx;
    s16 st;
    s32 tmp;
    s16 tmr;
    SubEntry *e;

    idx = p->unk8;
    if (idx < 0) {
        return 0;
    }
    st = p->unk2;
    if (st != 1) {
        if (st < 2) {
            if (st == 0) {
                e = (SubEntry *)((u8 *)D_800EC410.unk8228 + idx * 24);
                tmp = e->unk2;
                if (tmp == 1) {
                    p->unk2 = tmp;
                    EventCam_Start_8004D3BC(p->unkA - 1);
                    D_800EC410.unk8100 = 3;
                    p->unk6 = 0;
                    p->unk16 = func_800879B8(0, 0x7C);
                    Sound_PlaySE_800878D0(0x74);
                }
            }
        }
    } else {
        tmr = p->unk6 + 1;
        p->unk6 = tmr;
        if (tmr >= 0x59) {
            Sound_StopSE_80088144(0x7C, p->unk16);
            p->unk2 = 2;
        }
    }
    return 0;
}
