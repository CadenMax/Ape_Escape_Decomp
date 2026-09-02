#include "ctx.h"

typedef struct Entity801401E0 {
    /* 0x00 */ char pad00[0x24];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ s16 unk28;
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ char pad2E[0x94 - 0x2E];
    /* 0x94 */ s16 unk94;
    /* 0x96 */ s16 unk96;
    /* 0x98 */ s16 unk98;
    /* 0x9A */ s16 unk9A;
    /* 0x9C */ s16 unk9C;
    /* 0x9E */ s16 unk9E;
    /* 0xA0 */ char padA0[0xA6 - 0xA0];
    /* 0xA6 */ s16 unkA6;
    /* 0xA8 */ s16 unkA8;
    /* 0xAA */ s16 unkAA;
} Entity801401E0;

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void func_80055544(Entity801401E0 *, s16 *, s32, s32);
extern void func_80056364(Entity801401E0 *, s32);

void func_801401E0(Entity801401E0 *arg0) {
    s32 temp;

    arg0->unkAA = (arg0->unkAA + 0x22) % 0x1000;
    arg0->unk94 = (arg0->unk9A + ((func_8002FC40(arg0->unkAA) * arg0->unkA6) >> 12)) - arg0->unk24;
    temp = (func_8002FB70(arg0->unkAA) * arg0->unkA6) >> 12;
    arg0->unk96 = arg0->unk9C - arg0->unk28;
    arg0->unk98 = (arg0->unk9E + temp) - arg0->unk2C;
    func_80055544(arg0, &arg0->unk94, 0x3C, 0);
    func_80056364(arg0, 0x40);
}
