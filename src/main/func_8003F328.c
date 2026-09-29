#include "ctx.h"

typedef struct Struct800B4DC8 {
    char pad0[0x78];
    u8 unk78;
    u8 unk79;
    char pad7A[0x98 - 0x7A];
    s16 unk98;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;

extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern void func_800331D0(void);
extern s32 func_80033A5C(void);
extern void func_80037570(void);
extern s32 func_800405E4(s32 a);
extern s32 func_800339AC(void);
extern s32 func_800356E0(void);
extern void func_80035800(void);
extern void func_80036CF0(void);

void func_8003F328(void) {
    s32 mode;
    s32 t;

    D_800B4DC8_curMonkey->unk98--;
    t = (u16) D_800B4DC8_curMonkey->unk98;
    if ((t & 7) == 0) {
        switch (D_800B4DC8_curMonkey->unk78) {
        case 0xE:
            mode = 2;
            break;
        case 0x11:
            mode = 4;
            break;
        case 0x14:
            mode = 3;
            break;
        case 0x3B:
            mode = 1;
            break;
        default:
            mode = 0;
            break;
        }
        if (func_800405E4(mode) != 0) {
            D_800B4DC8_curMonkey->unk79 = 1;
            if (func_800339AC() != 0) {
                Monkey_QueueVoice_80033764(func_800356E0(), 0);
                func_80037570();
            } else {
                D_800B4DC8_curMonkey->unk79 = 1;
                func_80035800();
            }
        }
    } else if ((s16) t < 0) {
        switch (D_800B4DC8_curMonkey->unk78) {
        case 0xE:
            D_800B4DC8_curMonkey->unk78 = 0xF;
            break;
        case 0x11:
            D_800B4DC8_curMonkey->unk78 = 0x12;
            break;
        case 0x14:
            D_800B4DC8_curMonkey->unk78 = 0x15;
            break;
        default:
            D_800B4DC8_curMonkey->unk78 = 0x3C;
            break;
        }
        func_800331D0();
    } else if (func_80033A5C() != 0) {
        func_80036CF0();
    } else {
        func_800331D0();
    }
}
