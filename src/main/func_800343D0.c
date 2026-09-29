#include "ctx.h"

typedef struct {
    char pad00[0x96];
    u16 unk96;
    char pad98[0x222 - 0x98];
    u8 unk222;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern s32 func_80033CEC(s32 a);

void func_800343D0(void) {
    Struct800B4DC8 *temp_v1;

    temp_v1 = D_800B4DC8_curMonkey;
    temp_v1->unk96 = (u16) (temp_v1->unk96 + 1);
    func_80033CEC(7);
    Monkey_QueueVoice_80033764(0x48, 2);
    temp_v1 = D_800B4DC8_curMonkey;
    temp_v1->unk222 = (u8) (temp_v1->unk222 - 1);
}
