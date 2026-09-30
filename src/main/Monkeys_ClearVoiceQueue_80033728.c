#include "ctx.h"

typedef struct Struct800E6840 {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct800E6840;

extern Struct800E6840 D_800E6840_monkeyVoiceQueue[16];

void Monkeys_ClearVoiceQueue_80033728(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        D_800E6840_monkeyVoiceQueue[i].unk0 = -1;
        D_800E6840_monkeyVoiceQueue[i].unk4 = -1;
        D_800E6840_monkeyVoiceQueue[i].unk10 = 0;
        D_800E6840_monkeyVoiceQueue[i].unkC = 0;
        D_800E6840_monkeyVoiceQueue[i].unk8 = 0;
    }
}
