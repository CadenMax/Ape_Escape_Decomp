#include "ctx.h"

typedef struct Unk8013E730 {
    u8 unk00[0x1C];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 unk2E[0x73 - 0x2E];
    u8 unk73;
    u8 unk74[0x10];
} Unk8013E730;

extern void Effect_Spawn_80069918(s32, u16 *);
extern void Sound_PlaySE_800878D0(s32);
extern void Zako_AddHitSphere_8005815C(Unk8013E730 *, s32, s32, s32, s32, s32, s32);
extern void ZakoAI_Type56_SatelliteRemoveCollision_8013E27C(Unk8013E730 *);
extern void ZakoAI_Type56_SatelliteStopLoopSE_8013DA84(Unk8013E730 *);

void ZakoAI_Type56_SatelliteExplode_8013E3B8(Unk8013E730 *arg0) {
    u16 sp20[3];

    sp20[0] = arg0->unk24;
    sp20[1] = arg0->unk28;
    sp20[2] = arg0->unk2C;
    Effect_Spawn_80069918(0x102, sp20);
    Sound_PlaySE_800878D0(0x6E);
    Zako_AddHitSphere_8005815C(arg0, 0x12C, arg0->unk1C, (s16)(arg0->unk1E - 0x64), arg0->unk20, 0x201, 0x201);
    ZakoAI_Type56_SatelliteRemoveCollision_8013E27C(arg0);
    ZakoAI_Type56_SatelliteStopLoopSE_8013DA84(arg0);
}
