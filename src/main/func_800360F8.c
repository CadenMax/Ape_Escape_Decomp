#include "ctx.h"

typedef struct {
    u8 pad0[0x78];
    u8 unk78;
    u8 pad79[0x1D];
    u16 unk96;
    u8 pad98[0x54];
    u16 unkEC;
    u8 padEE[6];
    u16 unkF4;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;
extern void func_800331D0();
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);

void func_800360F8(void) {
    Struct800B4DC8 *p = D_800B4DC8_curMonkey;

    p->unkEC = p->unkF4;
    if (p->unk78 != 0x3D) {
        p->unk96 = 0;
        p->unk78 = 0x3D;
        func_800331D0();
        Monkey_QueueVoice_80033764(0x2B, 0);
    }
}
