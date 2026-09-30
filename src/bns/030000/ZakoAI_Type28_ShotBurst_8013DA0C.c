#include "ctx.h"

extern void Effect_Spawn_80069918(int, void *);

typedef struct Unk8013DA0C {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Unk8013DA0C;

void ZakoAI_Type28_ShotBurst_8013DA0C(Unk8013DA0C *arg0) {
    u16 sp10[4];
    s32 i;

    sp10[0] = arg0->unk0;
    sp10[1] = arg0->unk2;
    i = 0;
    sp10[2] = arg0->unk4;
    do {
        Effect_Spawn_80069918(0xA, sp10);
        if (i & 1) {
            Effect_Spawn_80069918(0x16, sp10);
        }
        i += 1;
    } while (i < 0x10);
    Effect_Spawn_80069918(5, sp10);
    Effect_Spawn_80069918(0x108, sp10);
}
