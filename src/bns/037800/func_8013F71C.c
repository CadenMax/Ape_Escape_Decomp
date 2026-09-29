#include "ctx.h"

typedef struct Unk800E6A20 {
    u8 pad00[0x80];
    u8 unk80;
    u8 pad81[0x63];
} Unk800E6A20;

typedef struct Actor {
    u8 pad00[0x44];
    s16 unk44;
    u8 pad46[0xC8 - 0x46];
    s8 unkC8;
    u8 padC9[0x1];
    s8 unkCA;
    u8 padCB[0xE0 - 0xCB];
    u32 unkE0;
} Actor;

extern Unk800E6A20 D_800E6A20_zako[];

extern void func_8013F608(Actor *);
extern void func_80058154(Actor *, s32);
extern void func_8013F56C(Actor *, Unk800E6A20 *);
extern void func_8013F448(Actor *, Unk800E6A20 *, s32, s32);
extern void func_8013F020(Actor *);
extern void func_8013EFDC(Actor *);
extern void func_80051DEC(Actor *);

void func_8013F71C(Actor *arg0) {
    Unk800E6A20 *p;

    p = &D_800E6A20_zako[arg0->unkCA];
    if (!((arg0->unkE0 >> 3) & 1)) {
        func_8013F608(arg0);
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    func_8013F56C(arg0, p);
    switch (p->unk80) {
    case 2:
        arg0->unkC8 = 10;
        break;
    case 7:
        func_8013F448(arg0, p, 0x1B, 0x23);
        func_8013F020(arg0);
        break;
    case 8:
        func_8013F448(arg0, p, 0x18, 0x50);
        func_8013F020(arg0);
        break;
    case 4:
        func_80051DEC(arg0);
        func_8013F020(arg0);
        break;
    case 5:
        func_8013F020(arg0);
        break;
    case 6:
        func_8013EFDC(arg0);
        break;
    }
}
