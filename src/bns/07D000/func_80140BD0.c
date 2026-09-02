#include "ctx.h"

typedef struct Entry {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s8  pad0C[0xC];
    u16 unk18;
    s8  pad1A[0x1E];
} Entry;

typedef struct Arg {
    s8  pad00[4];
    s16 unk4;
    s8  pad06[2];
    s16 unk8;
} Arg;

typedef struct Box {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
} Box;

extern u8 D_800EC410[];
extern void func_80091E04(s32, Box *, s32);

s32 func_80140BD0(Arg *arg0) {
    Box sp10;
    Entry *e;
    u8 *base;
    s16 t;

    base = D_800EC410;
    e = *(Entry **)(base + 0x8214) + arg0->unk4;
    e->unk18 |= 0x8000;
    t = arg0->unk8;
    if (t >= 0) {
        if (t < 2) {
            if (e->unk6 < 0x40) {
                return 0;
            }
        } else if (t < 4) {
            if (e->unkA < 0x40) {
                return 0;
            }
        }
    }
    sp10.x0 = e->unk0;
    sp10.y0 = e->unk2 + 0x20;
    sp10.x1 = e->unk4;
    sp10.y1 = e->unk6 + 0x60;
    sp10.x2 = e->unk8 + 0x40;
    sp10.y2 = e->unkA + 0x60;
    func_80091E04(arg0->unk8, &sp10, 0x80);
    return 0;
}
