#include "ctx.h"

typedef struct Entry {
    u8 unk00[0x12];
    u8 unk12;
    u8 unk13[0xF];
    s16 unk22;
    u8 unk24[0xE];
    u8 unk32[6];
} Entry;

typedef struct Foo {
    u8 unk0000[0x8214];
    Entry *unk8214;
    u8 *unk8218;
    u8 *unk821C;
} Foo;

extern Foo D_800EC410;
extern s32 func_80088A84(void);

s32 func_8013FA8C(void **arg0, void **arg1) {
    Entry *e;
    s16 t;

    e = &D_800EC410.unk8214[func_80088A84()];
    if (e->unk12 != 0xD) {
        return 0;
    }
    t = e->unk22;
    if (t < 0) {
        return 0;
    }
    *arg0 = D_800EC410.unk821C + t * 0x10;
    *arg1 = e->unk32;
    return 1;
}
