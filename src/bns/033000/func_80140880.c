#include "ctx.h"

typedef struct AnimEntry {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
} AnimEntry;

typedef struct Entity {
    /* 0x00 */ u8 unk00[0x24];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ u8 unk2C[0x44 - 0x2C];
    /* 0x44 */ s16 unk44;
    /* 0x46 */ u8 unk46[0x5C - 0x46];
    /* 0x5C */ u16 unk5C;
    /* 0x5E */ u8 unk5E[0x7F - 0x5E];
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ u8 unk80;
    /* 0x81 */ u8 unk81[0x88 - 0x81];
    /* 0x88 */ AnimEntry *unk88;
    /* 0x8C */ u8 unk8C[3];
    /* 0x8F */ u8 unk8F;
    /* 0x90 */ u8 unk90[0x9A - 0x90];
    /* 0x9A */ s16 unk9A;
    /* 0x9C */ s16 unk9C;
    /* 0x9E */ s16 unk9E;
    /* 0xA0 */ s16 unkA0;
    /* 0xA2 */ u8 unkA2[0xC8 - 0xA2];
    /* 0xC8 */ u8 unkC8;
    /* 0xC9 */ u8 unkC9;
    /* 0xCA */ u8 unkCA[0xD0 - 0xCA];
    /* 0xD0 */ s32 unkD0;
    /* 0xD4 */ u8 unkD4[0xE0 - 0xD4];
    /* 0xE0 */ u32 unkE0;
} Entity;

extern void func_8014074C(void);
extern void func_801400EC(Entity *);
extern void func_80058154(Entity *, s16);
extern s16 func_80056C78(Entity *, s32, s32, s32);
extern void func_8001F624(s32 *, s16, s16, s32);
extern s32 Obj_Countdown_800558AC(Entity *, s32);
extern s32 func_8005656C(Entity *, s16, s32, s16, s32);
extern void func_80140658(Entity *);
extern void func_80051DEC(Entity *);
extern void func_8005698C(Entity *);
extern s32 func_80140824(Entity *);
extern void func_801406E8(Entity *);
extern void func_8014059C(Entity *);
extern void func_80051E54(Entity *);
extern void func_801405C8(Entity *);

void func_80140880(Entity *arg0) {
    s32 temp_a0;
    s32 temp_s1;

    if (!((arg0->unkE0 >> 3) & 1)) {
        func_8014074C();
        arg0->unkA0 = 0x64;
        arg0->unkC8 = 0;
        arg0->unkC9 = 0;
        arg0->unkE0 = arg0->unkE0 & ~1;
        func_801400EC(arg0);
        arg0->unkE0 = arg0->unkE0 | 8;
    }
    func_80058154(arg0, arg0->unk44);
    temp_s1 = arg0->unk80;
    switch (temp_s1) {
    case 1:
        arg0->unkC8 = 0;
        func_8001F624(&arg0->unk24, func_80056C78(arg0, 0, 0, 0), arg0->unkA0, arg0->unkD0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            if (func_8005656C(arg0, arg0->unk9A, arg0->unk28, arg0->unk9E, 0x5DC) == 0) {
                func_80140658(arg0);
                arg0->unkC8 = 0xE;
                func_80051DEC(arg0);
            }
        }
        break;
    case 3:
        func_8005698C(arg0);
        temp_a0 = arg0->unk7F;
        if (arg0->unk5C >= arg0->unk88[temp_a0].unk2) {
            if (temp_a0 == 1) {
                arg0->unk7F = 4;
                arg0->unk5C = arg0->unk88[4].unk0;
            } else {
                arg0->unk80 = 4;
                arg0->unk7F = temp_s1;
                arg0->unk5C = arg0->unk88[temp_s1].unk0;
                arg0->unk8F = 0;
            }
        }
        break;
    case 4:
        if (func_80140824(arg0) == 0) {
            if (arg0->unk5C == arg0->unk88[arg0->unk7F].unk0 + 0x14) {
                func_801406E8(arg0);
            }
            if (arg0->unk8F >= 3) {
                arg0->unk80 = 6;
                arg0->unk7F = 0;
                arg0->unk5C = arg0->unk88[0].unk0;
                func_8014059C(arg0);
            }
        }
        break;
    case 6:
        func_80051E54(arg0);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 1;
            arg0->unk7F = 1;
            arg0->unk5C = arg0->unk88[1].unk0;
            func_8014059C(arg0);
            Obj_Countdown_800558AC(arg0, 0x3C);
        }
        break;
    }
    func_801405C8(arg0);
}
