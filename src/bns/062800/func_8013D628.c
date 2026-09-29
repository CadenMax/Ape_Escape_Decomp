#include "ctx.h"

typedef struct Half {
    s8 b[8];
} Half;

typedef struct Anim {
    Half h[2];
    s8 unk10;
    s8 unk11;
    s8 unk12;
    s8 unk13;
} Anim;

typedef struct Ent {
    u8 pad[0x7E];
    u8 unk7E;
    u8 pad2[0xE4 - 0x7F];
} Ent;

extern Anim *D_80144F34;
extern Ent D_800E6A20_zako[];
extern void func_8013D230(Half *, s32, s32, s32);

void func_8013D628(Anim *arg0) {
    Half sp[4];
    Anim *other;
    s32 mode;

    other = &D_80144F34[arg0->unk11];
    mode = 4;
    if (other->unk10 != 0) {
        sp[0] = arg0->h[0];
        sp[1] = arg0->h[1];
        sp[2] = other->h[0];
        sp[3] = other->h[1];
        if (D_800E6A20_zako[arg0->unk12].unk7E == 0x3C) {
            mode = 8;
        }
        func_8013D230(sp, arg0->unk10 - 1, other->unk10 - 1, mode);
    }
}
