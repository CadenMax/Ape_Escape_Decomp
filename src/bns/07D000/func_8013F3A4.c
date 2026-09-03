#include "ctx.h"

typedef struct Actor {
    u8 pad[0x80];
    u8 unk80;
    u8 unk81;
} Actor;

extern u32 D_800EC410;

extern void func_8013F058(Actor *, s32);
extern void func_8013F240(Actor *, s32);
extern void func_8013F1C0(Actor *);

void func_8013F3A4(Actor *arg0) {
    u8 temp_v1;

    if ((arg0->unk80 != 0x15) && (D_800EC410 & 1)) {
        temp_v1 = arg0->unk81;
        if (temp_v1 < 5U) {
            func_8013F058(arg0, 1);
            func_8013F058(arg0, 1);
            func_8013F058(arg0, 0);
            func_8013F240(arg0, 1);
            func_8013F240(arg0, 0);
            func_8013F1C0(arg0);
            func_8013F1C0(arg0);
            return;
        }
        if (temp_v1 < 0xAU) {
            func_8013F058(arg0, 1);
            func_8013F058(arg0, 0);
            func_8013F240(arg0, 1);
            func_8013F1C0(arg0);
            return;
        }
        if (temp_v1 < 0xFU) {
            func_8013F058(arg0, 1);
            func_8013F240(arg0, 1);
            return;
        }
        if (temp_v1 < 0x14U) {
            func_8013F058(arg0, 1);
        }
    }
}
