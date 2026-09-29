#include "ctx.h"

typedef struct {
    u16 unk_0;
    u16 unk_2;
} AnimRange;

typedef struct Entity {
    u8 pad_00[0x24];
    s32 unk_24;
    s32 unk_28;
    u8 pad_2C[0x44 - 0x2C];
    s16 unk_44;
    u8 pad_46[0x5C - 0x46];
    u16 unk_5C;
    u8 pad_5E[0x7F - 0x5E];
    u8 unk_7F;
    u8 unk_80;
    u8 pad_81[0x88 - 0x81];
    AnimRange *unk_88;
    u8 pad_8C[0x8F - 0x8C];
    u8 unk_8F;
    u8 pad_90[0x9A - 0x90];
    s16 unk_9A;
    s16 unk_9C;
    s16 unk_9E;
    s16 unk_A0;
    u8 pad_A2[0xC8 - 0xA2];
    u8 unk_C8;
    u8 unk_C9;
    u8 pad_CA[0xD0 - 0xCA];
    s32 unk_D0;
    u8 pad_D4[0xE0 - 0xD4];
    u32 unk_E0;
} Entity;

extern void func_80141038(void);
extern void func_80140A00(Entity *);
extern void func_80058154(Entity *, s16);
extern s32 func_80056C78(Entity *, s32, s32, s32);
extern void func_8001F624(s32 *, s16, s16, s32);
extern s32 Obj_Countdown_800558AC(Entity *, s32);
extern s32 func_8005656C(Entity *, s16, s32, s16, s32);
extern void func_80140F44(Entity *);
extern void func_80051DEC(Entity *);
extern void func_8005698C(Entity *);
extern s32 func_80141110(Entity *);
extern void func_80140FD4(Entity *);
extern void func_80140E88(Entity *);
extern void func_80051E54(Entity *);
extern void func_80140EB4(Entity *);

void func_8014116C(Entity *arg0) {
    u8 temp_a0;
    s32 temp_s1;

    if (!((arg0->unk_E0 >> 3) & 1)) {
        func_80141038();
        arg0->unk_A0 = 0x64;
        arg0->unk_C8 = 0;
        arg0->unk_C9 = 0;
        arg0->unk_E0 = arg0->unk_E0 & ~1;
        func_80140A00(arg0);
        arg0->unk_E0 = arg0->unk_E0 | 8;
    }
    func_80058154(arg0, arg0->unk_44);
    temp_s1 = arg0->unk_80;
    switch (temp_s1) {
    case 1:
        arg0->unk_C8 = 0;
        func_8001F624(&arg0->unk_24, (s16) func_80056C78(arg0, 0, 0, 0), arg0->unk_A0, arg0->unk_D0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            if (func_8005656C(arg0, arg0->unk_9A, arg0->unk_28, arg0->unk_9E, 0x5DC) == 0) {
                func_80140F44(arg0);
                arg0->unk_C8 = 0xE;
                func_80051DEC(arg0);
            }
        }
        break;
    case 3:
        func_8005698C(arg0);
        temp_a0 = arg0->unk_7F;
        if (arg0->unk_5C >= arg0->unk_88[temp_a0].unk_2) {
            if (temp_a0 == 1) {
                arg0->unk_7F = 4;
                arg0->unk_5C = arg0->unk_88[4].unk_0;
            } else {
                arg0->unk_80 = 4;
                arg0->unk_7F = temp_s1;
                arg0->unk_5C = arg0->unk_88[3].unk_0;
                arg0->unk_8F = 0;
            }
        }
        break;
    case 4:
        if (func_80141110(arg0) == 0) {
            if (arg0->unk_5C == arg0->unk_88[arg0->unk_7F].unk_0 + 0x14) {
                func_80140FD4(arg0);
            }
            if (arg0->unk_8F >= 3) {
                arg0->unk_80 = 6;
                arg0->unk_7F = 0;
                arg0->unk_5C = arg0->unk_88[0].unk_0;
                func_80140E88(arg0);
            }
        }
        break;
    case 6:
        func_80051E54(arg0);
        if (arg0->unk_5C >= arg0->unk_88[arg0->unk_7F].unk_2) {
            arg0->unk_80 = 1;
            arg0->unk_7F = 1;
            arg0->unk_5C = arg0->unk_88[1].unk_0;
            func_80140E88(arg0);
            Obj_Countdown_800558AC(arg0, 0x3C);
        }
        break;
    }
    func_80140EB4(arg0);
}
