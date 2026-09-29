#include "ctx.h"

typedef struct {
    char pad[0x50];
    s32 unk50;
} Struct_800B4DC8;

extern Struct_800B4DC8 *D_800B4DC8_curMonkey;
extern s32 func_80033240(s32 a);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);

void func_80035E8C(void) {
    func_80033240(0x36);
    D_800B4DC8_curMonkey->unk50 = 0;
    Monkey_QueueVoice_80033764(0x47, 3);
}
