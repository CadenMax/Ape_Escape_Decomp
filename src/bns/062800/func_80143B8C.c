#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Arg;

typedef struct {
    u8 pad[0x18];
    u16 unk18;
    u8 pad2[0x1E];
} Entry;

extern Entry *D_800EC410[];
extern s16 D_800EC2F8;

s32 func_80143B8C(Arg *arg0) {
    s16 idx;
    Entry *e;

    idx = arg0->unk4;
    e = D_800EC410[0x2085] + idx;
    if ((arg0->unk2 == 0) && (D_800EC2F8 == idx)) {
        e->unk18 = (e->unk18 & 0xFFF0) | 2;
        arg0->unk2 = 1;
    }
    return 0;
}
