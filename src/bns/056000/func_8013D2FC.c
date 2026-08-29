#include "ctx.h"

typedef struct Actor {
    char pad0[0x94];
    s16 unk94;
    s16 pad96;
    s16 unk98;
    char padA[0xA8 - 0x9A];
    u16 unkA8;
    s16 unkAA;
} Actor;

extern void func_80056DE4(Actor *, s32, s32, s32);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void func_8013D230(Actor *);

void func_8013D2FC(Actor *arg0, s16 arg1, s32 arg2) {
    func_80056DE4(arg0, 0, 0, arg1);
    arg0->unk94 = (s16) ((func_8002FC40(arg0->unkAA) * ((s32) (arg0->unkA8 << 0x10) >> 0x13)) >> 0xC);
    arg0->unk98 = (s16) ((func_8002FB70(arg0->unkAA) * ((s32) (arg0->unkA8 << 0x10) >> 0x13)) >> 0xC);
    if (arg2 != 0) {
        arg0->unk94 = arg0->unk94 * -1;
        arg0->unk98 = arg0->unk98 * -1;
    }
    func_8013D230(arg0);
}
