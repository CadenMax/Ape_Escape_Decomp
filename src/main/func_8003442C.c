#include "ctx.h"

typedef struct Struct800B4DC8 {
    char pad0[0x24];
    /* 0x24 */ s16 unk24;
    char pad26[2];
    /* 0x28 */ s16 unk28;
    char pad2A[2];
    /* 0x2C */ s16 unk2C;
    char pad2E[0x96 - 0x2E];
    /* 0x96 */ u16 unk96;
    char pad98[0x222 - 0x98];
    /* 0x222 */ u8 unk222;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;
extern Struct800B4DC8 *D_800B4DB8;

extern s32 func_80059324(SVECTOR *a, Struct800B4DC8 *b, s32 c, SVECTOR *d);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);

void func_8003442C(void) {
    SVECTOR sp10;
    SVECTOR sp18;

    D_800B4DC8_curMonkey->unk96 = D_800B4DC8_curMonkey->unk96 + 1;
    sp10.vx = D_800B4DC8_curMonkey->unk24;
    sp10.vy = D_800B4DC8_curMonkey->unk28 + 0xC8;
    sp10.vz = D_800B4DC8_curMonkey->unk2C;
    sp18.vx = D_800B4DB8->unk24 - D_800B4DC8_curMonkey->unk24;
    sp18.vx = D_800B4DB8->unk28 - D_800B4DC8_curMonkey->unk28;
    sp18.vx = D_800B4DB8->unk2C - D_800B4DC8_curMonkey->unk2C;
    func_80059324(&sp10, D_800B4DC8_curMonkey, 8, &sp18);
    Monkey_QueueVoice_80033764(0x49, 0);
    D_800B4DC8_curMonkey->unk222 = D_800B4DC8_curMonkey->unk222 - 1;
}
