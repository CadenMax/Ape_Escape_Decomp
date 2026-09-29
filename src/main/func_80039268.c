#include "ctx.h"

typedef struct {
    char pad[0x24];
    u16 unk24;
    char pad1[2];
    u16 unk28;
    char pad2[2];
    u16 unk2C;
} Struct_800B4DC8;

extern Struct_800B4DC8 *D_800B4DC8_curMonkey;
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);

void func_80039268(void) {
    u16 buf[3];

    buf[0] = D_800B4DC8_curMonkey->unk24;
    buf[1] = D_800B4DC8_curMonkey->unk28;
    buf[2] = D_800B4DC8_curMonkey->unk2C;
    Effect_Spawn_80069918(0x100, buf);
    Monkey_QueueVoice_80033764(0x72, 1);
}
