#include "ctx.h"

typedef struct Unk800B4DC8 {
    char unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Unk800B4DC8;

extern Unk800B4DC8 *D_800B4DC8_curMonkey;

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern s32 func_80033240(s32 a);

void func_80035EC4(void) {
    u16 buf[3];

    buf[0] = D_800B4DC8_curMonkey->unk24;
    buf[1] = D_800B4DC8_curMonkey->unk28;
    buf[2] = D_800B4DC8_curMonkey->unk2C;
    func_80033240(0x20);
    Effect_Spawn_80069918(5, buf);
    Effect_Spawn_80069918(5, buf);
    Monkey_QueueVoice_80033764(0x78, 0);
    Monkey_QueueVoice_80033764(0x78, 2);
}
