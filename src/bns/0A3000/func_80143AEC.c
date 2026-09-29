#include "ctx.h"

typedef struct Entry {
    s16 unk0;
    s16 unk2;
    s16 unk4[10];
} Entry;

typedef struct Obj {
    s32 unk0;
    s32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Obj;

typedef struct Glob {
    u8 pad0[0x812E];
    u16 unk812E;
    u8 pad8130[0x8228 - 0x8130];
    Entry *unk8228;
} Glob;

extern Glob D_800EC410;

extern s32 func_800879B8(s32, s32);
extern void func_80087C0C(s32, s32, s32, s16 *);
extern s32 Save_ProgressByte_8009648C(s32);
extern void func_800A3650(s32, s32, s32);

s32 func_80143AEC(Obj *arg0) {
    s16 sp10[3];
    Entry *p;

    if (D_800EC410.unk812E == 0x4E) {
        p = (Entry *)((s32)D_800EC410.unk8228 + arg0->unkE * sizeof(Entry));
        if (p->unk2 != 0) {
            if (arg0->unk8 < 0) {
                arg0->unk8 = func_800879B8(1, 0x91);
            } else {
                sp10[1] = -0x140;
                sp10[0] = 0;
                sp10[2] = 0xE00;
                func_80087C0C(0x91, arg0->unk8, 0x1800, sp10);
            }
        }
    } else {
        sp10[1] = -0x2048;
        sp10[0] = 0;
        sp10[2] = -0x2600;
        func_80087C0C(0x91, arg0->unk8, 0x1800, sp10);
    }
    if (Save_ProgressByte_8009648C(0xD) != 5) {
        func_800A3650(arg0->unkA, 0x1000, 0x1000);
        func_800A3650(arg0->unkC, 0x1000, 0x1000);
    }
    return 0;
}
