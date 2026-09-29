#include "ctx.h"

typedef struct {
    char pad[0x24];
    u16 unk24;
    u16 pad26;
    u16 unk28;
    u16 pad2A;
    u16 unk2C;
} StructC;

extern StructC *D_800B4DC8_curMonkey;
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void func_80039220(void) {
    u16 buf[3];

    buf[0] = D_800B4DC8_curMonkey->unk24;
    buf[1] = D_800B4DC8_curMonkey->unk28;
    buf[2] = D_800B4DC8_curMonkey->unk2C;
    Effect_Spawn_80069918(0x14, buf);
}
