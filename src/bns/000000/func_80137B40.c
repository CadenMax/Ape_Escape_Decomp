#include "ctx.h"

typedef struct {
    u8 pad0[0x8128];
    s16 unk8128;
    u8 pad1[4];
    s16 unk812E;
    u8 pad2[0x8162 - 0x8130];
    u16 unk8162;
} Gfx;

extern Gfx D_800EC410;

extern void func_8002E540(s32);
extern void func_80136074(s32);
extern void func_80011104(s32, s32);
extern s32 func_800116C0(void);
extern void func_800125B8(void);
extern void func_80096620(s32);
extern void func_80096440(s32, s32);

s32 func_80137B40(void) {
    func_8002E540(2);
    func_80136074(D_800EC410.unk8162);
    func_80011104(0, 0xC);
    for (;;) {
        if (func_800116C0() != 0) {
            break;
        }
        func_800125B8();
        func_8002E540(2);
    }
    switch (D_800EC410.unk8162) {
    case 0:
        D_800EC410.unk8128 = 8;
        D_800EC410.unk812E = 1;
        break;
    case 1:
        D_800EC410.unk8128 = 0xD;
        func_80096620(1);
        break;
    case 2:
        D_800EC410.unk8128 = 3;
        break;
    case 3:
        D_800EC410.unk8128 = 0xB;
        D_800EC410.unk812E = 0x4E;
        func_80011104(1, 0x4E);
        for (;;) {
            if (func_800116C0() != 0) {
                break;
            }
            func_800125B8();
            func_8002E540(2);
        }
        break;
    case 4:
        D_800EC410.unk8128 = 0x1D;
        func_80096620(4);
        break;
    case 5:
        D_800EC410.unk8128 = 0xD;
        func_80096620(5);
        break;
    case 6:
        D_800EC410.unk8128 = 0x23;
        break;
    case 7:
        func_80096440(0xB, 5);
        D_800EC410.unk8128 = 0xA;
        D_800EC410.unk812E = 6;
        break;
    case 8:
        D_800EC410.unk8128 = 0xB;
        D_800EC410.unk812E = 0x56;
        func_80011104(1, 0x56);
        for (;;) {
            if (func_800116C0() != 0) {
                break;
            }
            func_800125B8();
            func_8002E540(2);
        }
        break;
    }
    return 0;
}
