#include "ctx.h"

typedef struct Struct800B4DC8 {
    char pad[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;
extern Struct800B4DC8 *D_800B4DB8;
extern u8 D_800AECD4;

extern s32 func_80059324(SVECTOR *a, Struct800B4DC8 *b, s32 c, void *d);

void func_80033CEC(s32 arg0) {
    SVECTOR sp10;
    SVECTOR sp18;

    if ((u32) (arg0 - 3) < 2U) {
        sp10.vx = D_800B4DC8_curMonkey->unk24;
        sp10.vy = D_800B4DC8_curMonkey->unk28;
        sp10.vz = D_800B4DC8_curMonkey->unk2C;
    } else {
        sp10.vx = D_800B4DC8_curMonkey->unk24;
        sp10.vy = D_800B4DC8_curMonkey->unk28 - 0xC8;
        sp10.vz = D_800B4DC8_curMonkey->unk2C;
    }
    sp18.vx = D_800B4DB8->unk24 - D_800B4DC8_curMonkey->unk24;
    sp18.vy = D_800B4DB8->unk28 - D_800B4DC8_curMonkey->unk28;
    sp18.vz = D_800B4DB8->unk2C - D_800B4DC8_curMonkey->unk2C;
    if (arg0 == 6) {
        func_80059324(&sp10, D_800B4DC8_curMonkey, arg0, (void *) (u8) (D_800AECD4++ % 5));
    } else {
        func_80059324(&sp10, D_800B4DC8_curMonkey, arg0, &sp18);
    }
}
