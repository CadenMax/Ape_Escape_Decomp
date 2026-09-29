#include "ctx.h"

typedef struct Struct800B4DC8 {
    char pad0[0x24];
    s16 unk24;
    char pad26[2];
    s16 unk28;
    char pad2A[2];
    s16 unk2C;
    char pad2E[0x68];
    s16 unk96;
    char pad98[0xB8];
    s16 unk150;
    char pad152[0xD0];
    u8 unk222;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;
extern Struct800B4DC8 *D_800B4DB8;

extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern s32 func_80059324(SVECTOR *a, Struct800B4DC8 *b, s32 c, s32 d);
extern u16 func_80032E50(void);

void func_800342BC(s16 arg0) {
    SVECTOR sp10;
    SVECTOR sp18;
    Struct800B4DC8 *p;

    p = D_800B4DC8_curMonkey;
    p->unk96++;
    sp10.vx = p->unk24;
    sp10.vy = p->unk28 - 200;
    sp10.vz = p->unk2C;
    if (arg0 == 6) {
        func_80059324(&sp10, D_800B4DC8_curMonkey, 10, func_80032E50() % 3);
    } else {
        sp18.vx = D_800B4DB8->unk24 - p->unk24;
        sp18.vx = D_800B4DB8->unk28 - p->unk28;
        sp18.vx = D_800B4DB8->unk2C - p->unk2C;
        func_80059324(&sp10, p, 5, (s32)&sp18);
    }
    Monkey_QueueVoice_80033764(0x49, 0);
    D_800B4DC8_curMonkey->unk150 = 10;
    D_800B4DC8_curMonkey->unk222--;
}
