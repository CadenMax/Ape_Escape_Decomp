#include "ctx.h"

typedef struct Unk800E6840 {
    s32 sound;                          // sound id passed to Sound_PlaySEAt
    s16 delay;                          // frames until the sound plays (counts down; < 0 = slot free)
    u8 pad6[0x2];
    s32 x;                              // position the sound plays at (the monkey posX when queued)
    s32 y;                              // 0xC position (monkey posY when queued)
    s32 z;                              // 0x10 position (monkey posZ when queued)
} Unk800E6840;

extern Unk800E6840 D_800E6840_monkeyVoiceQueue[16];

extern void Sound_PlaySEAt_80087AF8(s32, SVECTOR *);

void Monkeys_UpdateVoiceQueue_800337E4(void) {
    SVECTOR pos;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (D_800E6840_monkeyVoiceQueue[i].delay == 0) {
            if (D_800E6840_monkeyVoiceQueue[i].sound > 0) {
                pos.vx = D_800E6840_monkeyVoiceQueue[i].x;
                pos.vy = D_800E6840_monkeyVoiceQueue[i].y;
                pos.vz = D_800E6840_monkeyVoiceQueue[i].z;
                Sound_PlaySEAt_80087AF8(D_800E6840_monkeyVoiceQueue[i].sound, &pos);
            }
        }

        if (D_800E6840_monkeyVoiceQueue[i].delay >= 0) {
            D_800E6840_monkeyVoiceQueue[i].delay--;
        }
    }
}
