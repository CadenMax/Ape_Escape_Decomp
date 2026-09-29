#include "ctx.h"

typedef struct Unk800B4DC8 {
    char pad0[0x78];
    u8 unk78;
} Unk800B4DC8;

extern Unk800B4DC8 *D_800B4DC8_curMonkey;

extern void func_800331D0(s32);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);

void func_8003643C(void) {
    Unk800B4DC8 *p = D_800B4DC8_curMonkey;

    if (p->unk78 != 0x17) {
        p->unk78 = 0x17;
        func_800331D0(0x17);
    }
    Monkey_QueueVoice_80033764(0x46, 0x1E);
}
