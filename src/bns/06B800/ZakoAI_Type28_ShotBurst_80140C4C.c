#include "ctx.h"

typedef struct Unk80140C4C {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Unk80140C4C;

extern void Effect_Spawn_80069918(s32, u16 *);

void ZakoAI_Type28_ShotBurst_80140C4C(Unk80140C4C *arg0) {
    u16 sp[3];
    s32 i;

    i = 0;
    do {
        i += 1;
        sp[0] = arg0->unk0;
        sp[1] = arg0->unk2;
        sp[2] = arg0->unk4;
        Effect_Spawn_80069918(0xA, sp);
    } while (i < 0x20);
}
