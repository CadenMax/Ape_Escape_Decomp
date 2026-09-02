#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ u16 unk28;
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 unk2E;
    char pad30[0x80 - 0x30];
    /* 0x80 */ u8 unk80;
    char pad81[0xB8 - 0x81];
    /* 0xB8 */ s32 unkB8;
    char padBC[0xE0 - 0xBC];
    /* 0xE0 */ u32 unkE0;
} Entity;

extern s32 D_80142000;

extern s32 func_8005830C(Entity *, s32);
extern s32 func_8005815C(Entity *, s32, s32, s32, s32, s32, s32);

void func_8013EF34(Entity *arg0) {
    s32 var_t0;
    s32 var_v1;

    if (D_80142000 != 0) {
        D_80142000 -= 1;
        return;
    }
    if (func_8005830C(arg0, 1) == 6) {
        if (arg0->unk80 != 0x11) {
            D_80142000 = 0xA;
        }
        return;
    }
    if (((arg0->unkE0 >> 1) & 1) != 0) {
        return;
    }
    var_t0 = 0x101;
    if (arg0->unk80 == 0x11) {
        var_t0 = 0x203;
        var_v1 = 0x801;
    } else {
        var_v1 = 0x800;
    }
    arg0->unkB8 = func_8005815C(arg0, 0x104, arg0->unk24, (s16)(arg0->unk28 - 0x190), arg0->unk2C, var_v1, var_t0);
}
