#include "ctx.h"

typedef struct Entry {
    u8 unk00[0x32];
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Entry;

typedef struct Arg {
    s32 unk00;
    s16 unk04;
    s16 unk06;
} Arg;

typedef struct Struct800EC2A0 {
    u8 unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Struct800EC2A0;

typedef struct Struct800EC410 {
    u8 unk0000[0x8214];
    Entry *unk8214;
} Struct800EC410;

extern Struct800EC2A0 D_800EC2A0_player;
extern Struct800EC410 D_800EC410;

extern void Sound_PlaySEAt_80087AF8(s32 arg0, Entry *arg1);

s32 func_8013E76C(Arg *arg0) {
    Entry *e;
    s16 v;

    if (D_800EC2A0_player.unk24 >= 0) {
        return 0;
    }
    if (D_800EC2A0_player.unk2C < -0x7FF) {
        return 0;
    }
    e = &D_800EC410.unk8214[arg0->unk04];
    v = e->unk32;
    if (v != 2 && v != 0x3C && v != 0x66 && v != 0xA0) {
        return 0;
    }
    Sound_PlaySEAt_80087AF8(0x9C, e);
    return 0;
}
