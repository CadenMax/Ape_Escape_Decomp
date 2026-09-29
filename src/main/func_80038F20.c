#include "ctx.h"

typedef struct Unk800B4DB0 {
    s8 unk0[4];
    s16 unk4;
    s8 unk6[0x82];
} Unk800B4DB0;

typedef struct Unk800B4DC8 {
    s8 unk0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    s8 unk2E[0x4A];
    u8 unk78;
    s8 unk79[3];
    u8 unk7C;
} Unk800B4DC8;

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

extern u32 D_800AEC40;
extern Unk800B4DB0 *D_800B4DB0;
extern Unk800B4DC8 *D_800B4DC8_curMonkey;

extern s32 func_80033C20(void);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void func_80038F20(void) {
    Vec3s16 sp10;
    Unk800B4DC8 *p;
    u8 state;

    if (D_800AEC40 % 3 != 0) {
        return;
    }
    p = D_800B4DC8_curMonkey;
    if (D_800B4DB0[p->unk7C].unk4 == 0) {
        return;
    }
    state = p->unk78;
    if (state == 0x1A) {
        return;
    }
    if (state == 0x35) {
        return;
    }
    if (func_80033C20() != 0) {
        return;
    }
    sp10.x = D_800B4DC8_curMonkey->unk24;
    sp10.y = D_800B4DC8_curMonkey->unk28 - 0x20;
    sp10.z = D_800B4DC8_curMonkey->unk2C;
    Effect_Spawn_80069918(9, &sp10);
}
