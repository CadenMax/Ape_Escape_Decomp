#include "ctx.h"

typedef struct Struct800B4DC8 {
    u8 unk0[0x78];
    u8 unk78;
    u8 unk79;
    u8 unk7A[2];
    u8 unk7C;
    u8 unk7D[0x1B];
    s16 unk98;
} Struct800B4DC8;

typedef struct StructAEA20 {
    s32 unk0;
    u32 unk4;
} StructAEA20;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;
extern u32 D_800AEC40;
extern StructAEA20 D_800AEA20_monkeyActionInfo[];

extern u16 func_80032E50(void);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern void func_80037570(void);
extern s32 func_80033A5C(void);
extern s32 func_800405E4(s32 a);
extern s32 func_800339AC(void);
extern s32 func_800356E0(void);
extern void func_80035800(void);

void func_8003F1AC(void) {
    Struct800B4DC8 *p;
    u8 var;
    u16 r;

    if (func_80033A5C() != 0) {
        if (((D_800AEC40 + D_800B4DC8_curMonkey->unk7C) % 3) == 0 && func_800405E4(1) != 0) {
            if (func_800339AC() != 0 ||
                ((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->unk78].unk4 >> 6) & 1) == 0) {
                Monkey_QueueVoice_80033764(func_800356E0(), 0);
                func_80037570();
            } else {
                D_800B4DC8_curMonkey->unk79 = 1;
                func_80035800();
            }
        }
    } else {
        r = func_80032E50();
        p = D_800B4DC8_curMonkey;
        p->unk98 = (r % 20) + 0xA;
        switch (p->unk78) {
        case 0xD:
            var = 0xE;
            break;
        case 0x10:
            var = 0x11;
            break;
        case 0x13:
            var = 0x14;
            break;
        case 0x3A:
            var = 0x3B;
            break;
        default:
            return;
        }
        p->unk78 = var;
    }
}
