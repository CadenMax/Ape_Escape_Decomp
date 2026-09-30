#include "ctx.h"
#include "monkey.h"

typedef struct Struct800E6840 {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct800E6840;

extern Monkey *D_800B4DC8_curMonkey;
extern Struct800E6840 D_800E6840_monkeyVoiceQueue[16];
extern u8 D_800A49E0[];
extern void func_800A3800(u8 *);

// Queues a positional monkey voice (sound `arg0`, `arg1`) at the current monkey's
// position in the 16-slot list D_800E6840_monkeyVoiceQueue; overflow prints "voice full".
void Monkey_QueueVoice_80033764(s32 arg0, s16 arg1) {
    Monkey *q;
    s32 i;

    i = 0;
    q = D_800B4DC8_curMonkey;
    while (i < 0x10) {
        if (D_800E6840_monkeyVoiceQueue[i].unk4 < 0) {
            D_800E6840_monkeyVoiceQueue[i].unk0 = arg0;
            D_800E6840_monkeyVoiceQueue[i].unk4 = arg1;
            D_800E6840_monkeyVoiceQueue[i].unk8 = q->posX;
            D_800E6840_monkeyVoiceQueue[i].unkC = q->posY;
            D_800E6840_monkeyVoiceQueue[i].unk10 = q->posZ;
            return;
        }
        i++;
    }
    func_800A3800(D_800A49E0);
}
