#include "ctx.h"

typedef struct Struct800E6840 {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct800E6840;

typedef struct Struct800B4DC8 {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;
extern Struct800E6840 D_800E6840[16];
extern u8 D_800A49E0[];
extern void func_800A3800(u8 *);

// Queues a positional monkey voice (sound `arg0`, `arg1`) at the current monkey's
// position in the 16-slot list D_800E6840; overflow prints "voice full".
void Monkey_QueueVoice_80033764(s32 arg0, s16 arg1) {
    Struct800B4DC8 *q;
    s32 i;

    i = 0;
    q = D_800B4DC8_curMonkey;
    while (i < 0x10) {
        if (D_800E6840[i].unk4 < 0) {
            D_800E6840[i].unk0 = arg0;
            D_800E6840[i].unk4 = arg1;
            D_800E6840[i].unk8 = q->unk24;
            D_800E6840[i].unkC = q->unk28;
            D_800E6840[i].unk10 = q->unk2C;
            return;
        }
        i++;
    }
    func_800A3800(D_800A49E0);
}
