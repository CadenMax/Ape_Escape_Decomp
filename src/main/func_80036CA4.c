#include "ctx.h"

typedef struct {
    char pad24[0x24];
    s16 unk24;
    char pad26[2];
    s16 unk28;
    char pad2A[2];
    s16 unk2C;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;
extern void func_8006B450(s16 a, s16 b, s16 c);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);

void func_80036CA4(void) {
    func_8006B450(D_800B4DC8_curMonkey->unk24, D_800B4DC8_curMonkey->unk28, D_800B4DC8_curMonkey->unk2C);
    Monkey_QueueVoice_80033764(0x79, 0);
    Monkey_QueueVoice_80033764(0x79, 2);
}
