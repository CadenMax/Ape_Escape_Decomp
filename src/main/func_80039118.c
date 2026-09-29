#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct UnkB4DC8 {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} UnkB4DC8;

extern UnkB4DC8 *D_800B4DC8_curMonkey;
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern s32 func_80032E50(void);

void func_80039118(void) {
    Vec3s sp10;
    Vec3s sp18;

    sp10.x = D_800B4DC8_curMonkey->unk24;
    sp10.y = D_800B4DC8_curMonkey->unk28;
    sp10.z = D_800B4DC8_curMonkey->unk2C;
    sp18.x = sp10.x - (((u16)func_80032E50() % 200) - 100);
    sp18.y = sp10.y - (((u16)func_80032E50() % 200) - 50);
    sp18.z = sp10.z - (((u16)func_80032E50() % 200) - 100);
    Effect_Spawn_80069918(7, &sp18);
}
