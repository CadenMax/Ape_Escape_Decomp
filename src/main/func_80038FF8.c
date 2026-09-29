#include "ctx.h"

typedef struct Vec3sL {
    s16 x;
    s16 y;
    s16 z;
} Vec3sL;

typedef struct Struct800B4DC8L {
    char pad0[0x24];
    s16 unk24;
    char pad26[2];
    s16 unk28;
    char pad2A[2];
    s16 unk2C;
} Struct800B4DC8L;

extern Struct800B4DC8L *D_800B4DC8_curMonkey;
extern u16 func_80032E50(void);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void func_80038FF8(void) {
    Vec3sL sp10;
    Vec3sL sp18;
    s32 i;

    sp10.x = D_800B4DC8_curMonkey->unk24;
    sp10.y = D_800B4DC8_curMonkey->unk28;
    sp10.z = D_800B4DC8_curMonkey->unk2C;
    for (i = 0; i < 6; i++) {
        sp18.x = sp10.x - (((u16)func_80032E50() % 200) - 100);
        sp18.y = sp10.y - (((u16)func_80032E50() % 200) - 50);
        sp18.z = sp10.z - (((u16)func_80032E50() % 200) - 100);
        Effect_Spawn_80069918(7, &sp18);
    }
}
