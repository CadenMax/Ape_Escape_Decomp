#include "ctx.h"

typedef struct Entity {
    u8 pad00[0x5C];
    u16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 pad80[8];
    u16 *unk88;
} Entity;

extern void func_8013DFC4(Entity *arg0, s32 arg1, s32 arg2, s32 arg3);

void func_8013E010(Entity *arg0) {
    u8 mode;
    s32 diff;
    u32 idx;

    mode = arg0->unk7F;
    diff = arg0->unk5C - arg0->unk88[mode * 2];

    switch (mode) {
    case 1:
        idx = diff - 4;
        if (idx < 5U) {
            func_8013DFC4(arg0, idx, 0xBE, -0x6E);
            func_8013DFC4(arg0, idx, -0xBE, 0xE6);
        } else {
            idx = diff - 0x11;
            if (idx < 5U) {
                func_8013DFC4(arg0, idx, -0xBE, -0x6E);
                func_8013DFC4(arg0, idx, 0xBE, 0xE6);
            }
        }
        break;
    case 2:
        idx = diff - 0x46;
        if (idx < 5U) {
            func_8013DFC4(arg0, idx, -0xBE, 0xE6);
            func_8013DFC4(arg0, idx, 0xBE, 0xE6);
        }
        break;
    case 4:
        func_8013DFC4(arg0, 0, -0xBE, 0xE6);
        func_8013DFC4(arg0, 0, 0xBE, 0xE6);
        func_8013DFC4(arg0, 0, -0xBE, -0x6E);
        func_8013DFC4(arg0, 0, 0xBE, -0x6E);
        break;
    }
}
