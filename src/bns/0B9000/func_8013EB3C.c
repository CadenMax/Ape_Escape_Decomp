#include "ctx.h"

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
} Entry;

typedef struct {
    u8 pad0[0x50];
    u32 unk50;
    u8 pad54[8];
    u16 unk5C;
    u8 pad5E[0x21];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 pad82[2];
    u8 unk84;
    u8 pad85[3];
    u16 *unk88;
    u8 pad8C[3];
    u8 unk8F;
} Actor;

extern Entry *func_800721D0(s32);
extern void func_800525C0(Actor *, Entry *);
extern void func_8013E26C(Actor *);
extern void func_80052884(Actor *);
extern void func_80051E54(Actor *);
extern void Obj_Countdown_800558AC(Actor *, s32);

void func_8013EB3C(Actor *arg0) {
    Entry *entry;

    if (arg0->unk8F != 0) {
        arg0->unk8F--;
        return;
    }
    if (arg0->unk80 == 9) {
        return;
    }
    if (arg0->unk50 >> 28 == 0xB) {
        entry = func_800721D0((u16)arg0->unk50 & 0xFFF);
        if ((entry->unk24 & 0xFF00) != 0xD00) {
            func_800525C0(arg0, entry);
            arg0->unk84 = 0x14;
            func_8013E26C(arg0);
            func_80052884(arg0);
            if (arg0->unk81 != 0) {
                arg0->unk80 = 9;
                arg0->unk7F = 0xB;
                arg0->unk5C = arg0->unk88[0x16];
            } else {
                arg0->unk80 = 0xA;
                arg0->unk7F = 1;
                arg0->unk5C = arg0->unk88[2];
                func_80051E54(arg0);
                Obj_Countdown_800558AC(arg0, 0x3C);
            }
        }
    }
}
