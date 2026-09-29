#include "ctx.h"

typedef struct UnkB4DC8b {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x79 - 0x30];
    u8 unk79;
    u8 pad7A[2];
    u8 unk7C;
    u8 pad7D[0xE6 - 0x7D];
    s16 unkE6;
} UnkB4DC8b;

typedef struct UnkB4DC0 {
    s32 unk0;
    u8 pad4[0x14];
} UnkB4DC0;

extern UnkB4DC8b *D_800B4DC8_curMonkey;
extern UnkB4DC0 *D_800B4DC0;

extern s32 func_8003B8A0(s16, s16, s32 *);
extern s32 func_800335F0(s32);
extern void func_80034F18(u16, VECTOR *);
extern s32 Vec_Distance_800346A4(VECTOR *, VECTOR *);
extern s32 func_80052C6C(s16);

s32 func_80037EAC(s16 arg0, s32 arg1) {
    VECTOR sp10;
    VECTOR sp20;
    s32 sp30;
    s32 flags;

    flags = func_8003B8A0(arg0, (s16)arg1, &sp30);
    if (((flags & 0x40) && func_800335F0(sp30) == 0) ||
        ((flags & 0x80) && func_800335F0(sp30) != 0) ||
        ((flags & 0x400) &&
         (sp20.vx = D_800B4DC8_curMonkey->unk24,
          sp20.vy = D_800B4DC8_curMonkey->unk28,
          sp20.vz = D_800B4DC8_curMonkey->unk2C,
          func_80034F18((u16)arg1, &sp10),
          sp30 < Vec_Distance_800346A4(&sp20, &sp10)))) {
        return 0;
    }
    if ((flags & 0x1000) && D_800B4DC8_curMonkey->unk7C != sp30) {
        return 0;
    }
    if ((flags & 0x200000) && D_800B4DC8_curMonkey->unk79 != 1) {
        return 0;
    }
    if ((flags & 0x400000) && D_800B4DC8_curMonkey->unk79 == 1) {
        return 0;
    }
    if ((flags & 0x40000) && func_80052C6C((s16)sp30) == 1) {
        return 0;
    }
    if ((D_800B4DC0[arg1].unk0 & 0x100) && arg1 != D_800B4DC8_curMonkey->unkE6) {
        return 0;
    }
    return 1;
}
