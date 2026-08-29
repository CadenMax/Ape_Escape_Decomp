#include "ctx.h"

typedef struct Actor {
    char unk00[0x60];
    /* 0x60 */ char unk60[0x18];
    /* 0x78 */ s32 unk78;
} Actor;

extern u32 D_800EC410;
extern u8 D_8014139C[];

extern void func_800702E4(s32 arg0, u8 *arg1, s32 arg2, s32 arg3, void *arg4);

void func_8013DC94(Actor *arg0) {
    s32 temp = arg0->unk78;

    if (D_800EC410 & 1) {
        func_800702E4(temp, D_8014139C, 1, 0, &arg0->unk60);
    }
}
