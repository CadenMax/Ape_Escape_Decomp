#include "ctx.h"

typedef struct {
    u16 x, y, z;
} Vec16_3;

typedef struct UnkB4DC8 {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2E[0x158 - 0x2E];
    s16 unk158;
    u8 pad15A[0x248 - 0x15A];
    u32 unk248;
} UnkB4DC8;

extern UnkB4DC8 *D_800B4DC8_curMonkey;
extern s32 func_80033240(s32 a);
extern void Sound_PlaySEAt_80087AF8(s32, Vec16_3 *);

void func_80035DF8(void) {
    Vec16_3 sp10;
    UnkB4DC8 *p;

    p = D_800B4DC8_curMonkey;
    func_80033240(0x30);
    if (!((p->unk248 >> 0x15) & 1)) {
        sp10.x = D_800B4DC8_curMonkey->unk24;
        sp10.y = D_800B4DC8_curMonkey->unk28;
        sp10.z = D_800B4DC8_curMonkey->unk2C;
        Sound_PlaySEAt_80087AF8(0x4E, &sp10);
        p->unk158 = 0x32;
        p->unk248 |= 0x200000;
    }
}
