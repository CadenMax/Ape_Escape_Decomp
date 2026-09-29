#include "ctx.h"

typedef struct {
    u8 pad00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} StructB;

extern StructB *D_800B4DC8_curMonkey;
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void func_800392BC(void) {
    u16 sp[3];

    sp[0] = D_800B4DC8_curMonkey->unk24;
    sp[1] = D_800B4DC8_curMonkey->unk28;
    sp[2] = D_800B4DC8_curMonkey->unk2C;
    Effect_Spawn_80069918(5, sp);
}
