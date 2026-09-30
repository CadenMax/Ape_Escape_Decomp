#include "ctx.h"

typedef struct Unk8013D740 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
} Unk8013D740;

extern void Effect_Spawn_80069918(s32, Unk8013D740 *);

void TrickCastle_FxDrift_8013D740(Unk8013D740 *fx) {
    fx->unk0 = fx->unk0 + fx->unk8;
    fx->unk2 = fx->unk2 + fx->unkA;
    fx->unk4 = fx->unk4 + fx->unkC;
    Effect_Spawn_80069918(0x2B, fx);
}
