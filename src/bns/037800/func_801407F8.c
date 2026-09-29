#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x48 - 0x30];
    s16 unk48;
    s16 unk4A;
    char pad4C[0x80 - 0x4C];
    u8 unk80;
    char pad81[0x96 - 0x81];
    s16 unk96;
    char pad98[0x9A - 0x98];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    char padA0[0xA6 - 0xA0];
    s16 unkA6;
    char padA8[0xAA - 0xA8];
    s16 unkAA;
    char padAC[0xB0 - 0xAC];
    s16 unkB0;
    char padB2[0xB4 - 0xB2];
    s32 unkB4;
    char padB8[0xE0 - 0xB8];
    u32 unkE0;
} Entity;

extern s32 D_800EC2C8;
extern u16 D_800AE9D2;

extern void func_80140760(void);
extern void func_80055E8C(Entity *, s32);
extern void Obj_ApplyVelocity_80055510(Entity *);
extern s32 func_800567D8(Entity *, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Entity *, s32);
extern void func_80140684(Entity *);
extern s32 func_8005830C(Entity *, s32);
extern void func_8014055C(Entity *);
extern s32 func_80058240(Entity *, s32, s32, s32, s32, s32, s32);
extern void func_801406D8(Entity *);
extern s32 func_80056E9C(s32, s32, s32);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern void func_801405AC(Entity *);

void func_801407F8(Entity *arg0) {
    s32 temp_v0;
    u16 temp;

    if (!((arg0->unkE0 >> 3) & 1)) {
        func_80140760();
        arg0->unkE0 |= 8;
    }
    switch (arg0->unk80) {
    case 1:
        func_80055E8C(arg0, 0x32);
        arg0->unk96 = 0;
        Obj_ApplyVelocity_80055510(arg0);
        if ((arg0->unk9C < D_800EC2C8) && ((D_800EC2C8 - arg0->unk9C) < 0x800) &&
            (func_800567D8(arg0, 0x168, -0x1000, 0x400) != 0)) {
            arg0->unk80 = 2;
            arg0->unkB0 = 0x71;
            temp = (D_800AE9D2 * 5) + 1;
            D_800AE9D2 = temp;
            Obj_Countdown_800558AC(arg0, ((((u32) temp >> 8) * 5) >> 6) + 0x28);
        }
        break;
    case 2:
        func_80140684(arg0);
        if (func_8005830C(arg0, 0) == 6) {
            func_8014055C(arg0);
            return;
        }
        arg0->unkB4 = func_80058240(arg0, 0x32, (s16) arg0->unk24, (s16) arg0->unk28,
                                    (s16) arg0->unk2C, arg0->unk48, arg0->unk4A);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 3;
        }
        break;
    case 3:
        func_801406D8(arg0);
        if (func_80056E9C(arg0->unk9A - arg0->unk24, arg0->unk9E - arg0->unk2C, arg0->unkA6) != 0) {
            temp_v0 = arg0->unk9C - arg0->unk28;
            if (temp_v0 < 0) {
                goto neg;
            }
            if (temp_v0 < 0x14) {
                goto block21;
            }
            goto end;
        neg:
            if ((arg0->unk28 - arg0->unk9C) >= 0x14) {
                goto end;
            }
        block21:
            arg0->unkAA = (Math_AngleXZ_80046360(arg0->unk24 - arg0->unk9A, arg0->unk2C - arg0->unk9E) + 0x1400) % 0x1000;
            arg0->unk80 = 1;
            arg0->unk96 = 0;
            arg0->unkB0 = 0x7D;
            arg0->unk28 = arg0->unk9C;
        }
        break;
    }
end:
    func_801405AC(arg0);
}
