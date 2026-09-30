#include "ctx.h"

typedef struct {
    u8 pad0[0x1C];
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
    u8 pad1F[0x24 - 0x1F];
    u16 unk24;
    u16 pad26;
    u16 unk28;
} Struct800EC060;

typedef struct {
    u8 pad[0x3C0];
    u16 field3C0;
    u16 field3C2;
    u16 field3C4;
    u16 field3C6;
} StructRegs;

extern Struct800EC060 D_800EC060;
extern void func_80031650(u8 arg0, u8 arg1, u8 arg2);

// // Room_Enter helper: passes D_800EC060 bytes +0x1C..+0x1E to func_80031650 and copies its +0x24/+0x28 halfwords to scratchpad 0x1F8003C0/0x1F8003C2 (0x1F8003C4/C6 zeroed).
void func_80032418(void) {
    u16 t0;
    u16 t1;
    StructRegs *regs = (StructRegs *)0x1F800000;

    func_80031650(D_800EC060.unk1C, D_800EC060.unk1D, D_800EC060.unk1E);
    t0 = D_800EC060.unk24;
    t1 = D_800EC060.unk28;
    regs->field3C6 = 0;
    regs->field3C4 = 0;
    regs->field3C0 = t0;
    regs->field3C2 = t1;
}
