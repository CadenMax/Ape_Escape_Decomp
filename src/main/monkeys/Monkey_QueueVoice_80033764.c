#include "ctx.h"
#include "monkey.h"

typedef struct Struct800E6840 {
    s32 sound;                          // sound id passed to Sound_PlaySEAt
    s16 delay;                          // frames until the sound plays (counts down; < 0 = slot free)
    s16 unk6;
    s32 x;                              // position the sound plays at (the monkey posX when queued)
    s32 y;                              // 0xC position (monkey posY when queued)
    s32 z;                              // 0x10 position (monkey posZ when queued)
} Struct800E6840;

extern Monkey *D_800B4DC8_curMonkey;
extern Struct800E6840 D_800E6840_monkeyVoiceQueue[16];
extern u8 D_800A49E0_strVoiceFull[];
extern void func_800A3800(u8 *);

// Queues a positional monkey voice (`sound`, `param`) at the current monkey's
// position in the 16-slot list D_800E6840_monkeyVoiceQueue; overflow prints "voice full".
void Monkey_QueueVoice_80033764(s32 sound, s16 param) {
    Monkey *m;
    s32 i;

    i = 0;
    m = D_800B4DC8_curMonkey;
    while (i < 0x10) {
        if (D_800E6840_monkeyVoiceQueue[i].delay < 0) {
            D_800E6840_monkeyVoiceQueue[i].sound = sound;
            D_800E6840_monkeyVoiceQueue[i].delay = param;
            D_800E6840_monkeyVoiceQueue[i].x = m->posX;
            D_800E6840_monkeyVoiceQueue[i].y = m->posY;
            D_800E6840_monkeyVoiceQueue[i].z = m->posZ;
            return;
        }
        i++;
    }
    func_800A3800(D_800A49E0_strVoiceFull);
}
