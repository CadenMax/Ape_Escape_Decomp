#include "ctx.h"

typedef struct Actor {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char unk30[0x94 - 0x30];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
} Actor;

extern s32 func_8013D210(Actor *);
extern s32 func_8013D240(Actor *);

void func_8013D27C(Actor *arg0) {
    if ((func_8013D210(arg0) == 0) && (func_8013D240(arg0) != 0)) {
        arg0->unk98 = 0;
        arg0->unk94 = 0;
        arg0->unk24 = arg0->unk9A;
        arg0->unk2C = arg0->unk9E;
    }
}
