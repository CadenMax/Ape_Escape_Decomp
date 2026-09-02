#include "ctx.h"

typedef struct Actor {
    u8 pad[0x80];
    u8 unk80;
    u8 unk81;
} Actor;

extern u32 D_800EC410;
extern void func_8013EF18(Actor *);
extern void func_8013F084(Actor *);
extern void func_8013F01C(Actor *);

void func_8013F184(Actor *arg0) {
    u8 temp_v1;

    if (arg0->unk80 == 0xD) {
        return;
    }
    if ((D_800EC410 & 1) == 0) {
        return;
    }
    temp_v1 = arg0->unk81;
    if (temp_v1 < 5U) {
        func_8013EF18(arg0);
        func_8013EF18(arg0);
        func_8013EF18(arg0);
        func_8013F084(arg0);
        func_8013F084(arg0);
        func_8013F01C(arg0);
    } else if (temp_v1 < 0xAU) {
        func_8013EF18(arg0);
        func_8013EF18(arg0);
        func_8013F084(arg0);
        func_8013F01C(arg0);
    } else if (temp_v1 < 0xFU) {
        func_8013EF18(arg0);
        func_8013F01C(arg0);
    } else if (temp_v1 < 0x14U) {
        func_8013EF18(arg0);
    }
}
