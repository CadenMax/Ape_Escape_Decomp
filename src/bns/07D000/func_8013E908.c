#include "ctx.h"

typedef struct {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Unk8013E908;

extern u8 D_80141B10[];
extern void func_800702E4(SVECTOR *, void *, int, int, int);

void func_8013E908(Unk8013E908 *arg0) {
    SVECTOR sp18;

    sp18.vx = arg0->unk24;
    sp18.vy = arg0->unk28 - 0x40;
    sp18.vz = arg0->unk2C;
    func_800702E4(&sp18, D_80141B10, 1, 0, 0);
    func_800702E4(&sp18, D_80141B10 + 0x54, 1, 0, 0);
}
