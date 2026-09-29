#include "ctx.h"

typedef struct {
    char pad[0x96];
    u16 unk96;
    char pad2[0x222 - 0x98];
    u8 unk222;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;
extern void func_80033CEC(s32 a);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);

void func_80033E10(void) {
    Struct800B4DC8 *temp_v1;

    temp_v1 = D_800B4DC8_curMonkey;
    temp_v1->unk96 = temp_v1->unk96 + 1;
    func_80033CEC(6);
    Monkey_QueueVoice_80033764(0x4B, 5);
    temp_v1 = D_800B4DC8_curMonkey;
    temp_v1->unk222 = temp_v1->unk222 - 1;
}
