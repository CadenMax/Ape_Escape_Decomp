#include "ctx.h"

typedef struct {
    u8 pad[0x3E];
    s16 unk3E;
} Unk170F00;

typedef struct {
    u8 pad[0x26];
    u8 unk26;
    u8 pad2[0x120 - 0x27];
} Unk120;

typedef struct {
    u16 unk0;
    u8 pad[0x18];
    u16 unk1A;
    u8 pad2[0x66 - 0x1C];
} Unk66;

extern Unk170F00 D_80170F00;
extern Unk120 D_8016F3F8[];
extern Unk66 D_8016E370[];

void func_80127F58(s16 mode) {
    Unk170F00 *p = &D_80170F00;
    switch (mode) {
    case 0:
        p->unk3E = 0x3C;
        break;
    case 1:
        p->unk3E = 0x32;
        break;
    }
}

s32 func_80127F94(s16 mode) {
    s32 mask = 0;
    u8 i;
    s32 bit;
    Unk66 *e;
    Unk120 *p = D_8016F3F8;

    for (i = 0; i < 24U; i++, p++) {
        switch (mode) {
        case 0:
            e = &D_8016E370[i];
            bit = 0;
            if (e->unk1A == 1) {
                bit = e->unk0 == 1;
            }
            mask |= bit << i;
            break;
        case 1:
            e = &D_8016E370[i];
            bit = 0;
            if (e->unk1A == 0) {
                bit = e->unk0 == 1;
            }
            mask |= bit << i;
            break;
        case 2:
            mask |= p->unk26 << i;
            break;
        }
    }
    return mask;
}
