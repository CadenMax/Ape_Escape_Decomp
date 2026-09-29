#include "ctx.h"

typedef struct {
    u8 pad0[0x812A];
    u16 unk812A;
    u16 unk812C;
    u16 unk812E;
    u16 unk8130;
    u16 unk8132;
    u8 unk8134;
} Game;

typedef struct {
    u8 pad0[0x88];
    s8 unk88;
    s8 unk89;
    s8 unk8A;
    s8 unk8B;
    u8 pad8C[0xA4 - 0x8C];
    s32 unkA4;
} State;

typedef struct {
    u8 pad0[0x18];
    s16 unk18;
    s16 unk1A;
} Cur;

extern Game D_800EC410;
extern State D_800F51E0_gadgets;
extern Cur D_800F5290;
extern s8 D_800EC392_heldGadget;
extern u8 D_800F5283;
extern void func_8007CA38(void);
extern void func_8007CA70(void);
extern s32 func_8007B024(s32);
extern void Gadget_Switch_8007ACC4(s32, s32);
extern void func_80081A10(void);

void func_8007B1CC(void) {
    s32 r;

    r = D_800EC392_heldGadget;
    switch (D_800EC410.unk8134) {
    case 0:
    case 7:
    case 8:
        r = 0;
        D_800F51E0_gadgets.unk89 = -1;
        D_800F51E0_gadgets.unk8A = -1;
        D_800F51E0_gadgets.unk8B = 1;
        D_800F51E0_gadgets.unk88 = 0;
        D_800F51E0_gadgets.unkA4 = 3;
        func_8007CA38();
        break;
    case 1:
        switch (D_800EC410.unk812A) {
        case 14:
            r = func_8007B024(r);
            break;
        case 15:
            r = func_8007B024(r);
            break;
        case 3:
            func_8007CA38();
            D_800F51E0_gadgets.unk88 = -1;
            D_800F51E0_gadgets.unk89 = -1;
            D_800F51E0_gadgets.unk8A = -1;
            if (D_800EC410.unk812E == 19) {
                D_800F51E0_gadgets.unk8B = -1;
                r = 9;
            } else {
                D_800F51E0_gadgets.unk8B = 6;
                r = 6;
            }
            break;
        }
        break;
    case 2:
        if (D_800EC410.unk812E == 90 && D_800EC410.unk8132 != 0) {
            func_8007CA70();
            r = D_800EC392_heldGadget;
        } else if (D_800EC410.unk812E >= 92 && D_800EC410.unk812E < 99) {
            r = func_8007B024(r);
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    }
    D_800EC392_heldGadget = 9;
    D_800F5290.unk18 = -1;
    D_800F5290.unk1A = -1;
    D_800F5283 = 1;
    Gadget_Switch_8007ACC4(r, -1);
    func_80081A10();
}
