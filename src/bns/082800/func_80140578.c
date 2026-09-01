#include "ctx.h"

typedef struct Actor {
    char pad0[0x24];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    char pad2E[0x60 - 0x2E];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char pad66[0x80 - 0x66];
    u8 unk80;
    char pad81[0xB8 - 0x81];
    s32 unkB8;
    char padBC[0xC8 - 0xBC];
    u8 unkC8;
    char padC9[0xDE - 0xC9];
    u8 unkDE;
} Actor;

extern s32 func_8005830C(Actor *, s32);
extern s32 func_80058240(Actor *, s32, s16, s16, s32, s32, s32);

void func_80140578(Actor *arg0) {
    u8 temp_v0;

    if (arg0->unkC8 != 0) {
        if (arg0->unk80 != 7) {
            temp_v0 = arg0->unkDE;
            if (temp_v0 != 0) {
                arg0->unkDE = temp_v0 - 1;
                return;
            }
            if (func_8005830C(arg0, 1) == 6) {
                arg0->unkDE = 0xA;
                return;
            }
            arg0->unkB8 = func_80058240(arg0, 0x96,
                (s16)(arg0->unk24 + ((arg0->unk60 * 0x7D) >> 0xB)),
                (s16)(arg0->unk28 - 0xC8),
                (s16)(arg0->unk2C + ((arg0->unk64 * 0x7D) >> 0xB)),
                0, 0x100);
        }
    }
}
