#include "ctx.h"

typedef struct Entity {
    /* 0x00 */ u8 pad0[0x44];
    /* 0x44 */ s16 unk44;
    /* 0x46 */ u8 pad46[0x16];
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ u8 pad5E[0x21];
    /* 0x7F */ s8 unk7F;
    /* 0x80 */ u8 unk80;
    /* 0x81 */ u8 pad81[0x7];
    /* 0x88 */ u16 *unk88;
    /* 0x8C */ u8 pad8C[0x3];
    /* 0x8F */ s8 unk8F;
    /* 0x90 */ u8 pad90[0xA];
    /* 0x9A */ s16 unk9A;
    /* 0x9C */ u8 pad9C[0x2];
    /* 0x9E */ s16 unk9E;
    /* 0xA0 */ s16 unkA0;
    /* 0xA2 */ u8 padA2[0x4];
    /* 0xA6 */ s16 unkA6;
    /* 0xA8 */ s16 unkA8;
    /* 0xAA */ u8 padAA[0x6];
    /* 0xB0 */ s16 unkB0;
    /* 0xB2 */ u8 padB2[0x2E];
    /* 0xE0 */ u32 unkE0;
} Entity;

extern void func_80058154(Entity *, s32);
extern void func_80056258(Entity *, s32, s32, s32, s32);
extern s32 func_80057014(Entity *, s32);
extern s32 func_80056DE4(Entity *, s32, s32, s32);

void func_801411B8(Entity *arg0) {
    if (((arg0->unkE0 >> 3) & 1) == 0) {
        arg0->unkA0 = 0x32;
        arg0->unkB0 = 0x5B;
        arg0->unkA8 = 0;
        arg0->unk8F = 0;
        arg0->unk7F = 0;
        arg0->unkE0 |= 0x10000;
        arg0->unk5C = *arg0->unk88;
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    func_80056258(arg0, arg0->unk9A, arg0->unk9E, arg0->unkA6,
                  (((s32) (u16) arg0->unkA8 << 16) >> 19) + 4);
    switch (arg0->unk80) {
    case 1:
        if (func_80057014(arg0, 0x15E) != 0) {
            arg0->unk80 = 2;
        }
        break;
    case 2:
        if (func_80056DE4(arg0, 0x14, 0x50, -6) != 0) {
            arg0->unkA8 = 0;
            arg0->unk80 = 1;
        }
        break;
    }
}
