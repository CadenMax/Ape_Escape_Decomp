#include "ctx.h"

typedef struct UnkE78C0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} UnkE78C0;

typedef struct UnkE7890 {
    u8 pad0[0x23];
    u8 count;
} UnkE7890;

typedef struct UnkArg0 {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} UnkArg0;

extern UnkE7890 D_800E7890_zakoCtl;
extern UnkE78C0 D_800E78C0[];

UnkE78C0 *func_80057160(UnkArg0 *arg0, s16 arg1, s16 arg2) {
    UnkE78C0 *p;

    if (D_800E7890_zakoCtl.count < 10) {
        p = &D_800E78C0[D_800E7890_zakoCtl.count];
        p->unk8 = arg1;
        p->unkA = arg2;
        p->unk0 = arg0->unk24;
        p->unk2 = arg0->unk28;
        p->unk4 = arg0->unk2C;
        D_800E7890_zakoCtl.count++;
        return p;
    }
    return 0;
}
