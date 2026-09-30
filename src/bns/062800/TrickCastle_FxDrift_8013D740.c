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

void TrickCastle_FxDrift_8013D740(Unk8013D740 *arg0) {
    arg0->unk0 = arg0->unk0 + arg0->unk8;
    arg0->unk2 = arg0->unk2 + arg0->unkA;
    arg0->unk4 = arg0->unk4 + arg0->unkC;
    Effect_Spawn_80069918(0x2B, arg0);
}
