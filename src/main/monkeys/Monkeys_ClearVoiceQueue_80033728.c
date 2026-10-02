#include "ctx.h"

typedef struct Struct800E6840 {
    s32 sound;                          // sound id passed to Sound_PlaySEAt
    s16 delay;                          // frames until the sound plays (counts down; < 0 = slot free)
    s16 unk6;
    s32 x;                              // position the sound plays at (the monkey posX when queued)
    s32 y;                              // 0xC position (monkey posY when queued)
    s32 z;                              // 0x10 position (monkey posZ when queued)
} Struct800E6840;

extern Struct800E6840 D_800E6840_monkeyVoiceQueue[16];

void Monkeys_ClearVoiceQueue_80033728(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        D_800E6840_monkeyVoiceQueue[i].sound = -1;
        D_800E6840_monkeyVoiceQueue[i].delay = -1;
        D_800E6840_monkeyVoiceQueue[i].z = 0;
        D_800E6840_monkeyVoiceQueue[i].y = 0;
        D_800E6840_monkeyVoiceQueue[i].x = 0;
    }
}
