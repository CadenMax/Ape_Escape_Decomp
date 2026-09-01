#include "ctx.h"

typedef struct {
    char pad[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Obj0;

typedef struct {
    char pad[0x28];
    s16 unk28;
} Obj1;

extern u16 D_800AE9D0;
extern void func_800A3820(void *, int, int);
extern void func_8013E068(SVECTOR *, s16);

void func_8013F354(Obj0 *a, Obj1 *b) {
    SVECTOR sp10;
    SVECTOR sp18;

    func_800A3820(&sp18, 0, 8);
    D_800AE9D0 = D_800AE9D0 * 5 + 1;
    sp18.vx = (a->unk24 + (D_800AE9D0 >> 8)) - 0x80;
    D_800AE9D0 = D_800AE9D0 * 5 + 1;
    sp18.vy = (a->unk28 - (D_800AE9D0 >> 8)) - 0x40;
    D_800AE9D0 = D_800AE9D0 * 5 + 1;
    sp18.vz = (a->unk2C + (D_800AE9D0 >> 8)) - 0x80;
    sp10 = sp18;
    func_8013E068(&sp10, b->unk28);
}
