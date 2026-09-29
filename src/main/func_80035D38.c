#include "ctx.h"

typedef struct {
    u16 x, y, z;
} Vec16_3;

typedef struct {
    char pad0[0x24];
    u16 unk24;
    u16 pad26;
    u16 unk28;
    u16 pad2A;
    u16 unk2C;
    char pad2E[0x92 - 0x2E];
    s16 unk92;
    char pad94[0xE2 - 0x94];
    u8 unkE2;
    u8 padE3;
    s16 unkE4;
    char padE6[0x124 - 0xE6];
    s16 unk124;
    char pad126[0x158 - 0x126];
    s16 unk158;
    char pad15A[0x248 - 0x15A];
    u32 unk248;
} UnkB4DC8;

extern UnkB4DC8 *D_800B4DC8_curMonkey;

extern s32 func_80033240(s32 a);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern void Sound_PlaySEAt_80087AF8(s32, Vec16_3 *);

void func_80035D38(void) {
    Vec16_3 sp10;
    UnkB4DC8 *p;

    p = D_800B4DC8_curMonkey;
    func_80033240(0x2F);
    p->unkE2 = 0x1E;
    p->unk92 = 0;
    p->unk124 = 0x78;
    p->unkE4 = p->unk28 + 0x80;
    Monkey_QueueVoice_80033764(0x47, 3);
    if (!((p->unk248 >> 0x15) & 1)) {
        sp10.x = D_800B4DC8_curMonkey->unk24;
        sp10.y = D_800B4DC8_curMonkey->unk28;
        sp10.z = D_800B4DC8_curMonkey->unk2C;
        Sound_PlaySEAt_80087AF8(0x4E, &sp10);
        p->unk158 = 0x32;
        p->unk248 |= 0x200000;
    }
}
