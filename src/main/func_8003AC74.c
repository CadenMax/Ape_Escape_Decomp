#include "ctx.h"

typedef struct UnkB4DC0 {
    u32 unk0;
    u8 pad4[0xB - 0x4];
    u8 unkB;
    u8 padC[0x18 - 0xC];
} UnkB4DC0;

typedef struct UnkB4DC8 {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x176 - 0x30];
    s16 unk176[(0x1DA - 0x176) / 2];
} UnkB4DC8;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Vec3i {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

extern UnkB4DC0 *D_800B4DC0;
extern UnkB4DC8 *D_800B4DC8_curMonkey;
extern UnkB4DC8 *D_800B4DB8;

extern s32 func_8003388C(s16, s16);
extern void func_80034F18(u16, Vec3i *);
extern s16 func_800348EC(Vec3s *, Vec3s *);

void func_8003AC74(s16 arg0) {
    Vec3i pos;
    Vec3s a;
    Vec3s b;
    s32 i;

    a.x = D_800B4DB8->unk24 - D_800B4DC8_curMonkey->unk24;
    a.y = D_800B4DB8->unk28 - D_800B4DC8_curMonkey->unk28;
    a.z = D_800B4DB8->unk2C - D_800B4DC8_curMonkey->unk2C;
    for (i = 0; i < D_800B4DC0[arg0].unkB; i++) {
        func_80034F18(func_8003388C(arg0, i), &pos);
        b.x = pos.x - D_800B4DC8_curMonkey->unk24;
        b.y = pos.y - D_800B4DC8_curMonkey->unk28;
        b.z = pos.z - D_800B4DC8_curMonkey->unk2C;
        D_800B4DC8_curMonkey->unk176[i] = func_800348EC(&a, &b);
    }
}
