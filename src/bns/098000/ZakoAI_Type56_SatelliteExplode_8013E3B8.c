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

void ZakoAI_Type56_SatelliteExplode_8013E3B8(Unk8013E730 *sat) {
    u16 pos[3];

    pos[0] = sat->unk24;
    pos[1] = sat->unk28;
    pos[2] = sat->unk2C;
    Effect_Spawn_80069918(0x102, pos);
    Sound_PlaySE_800878D0(0x6E);
    Zako_AddHitSphere_8005815C(sat, 0x12C, sat->unk1C, (s16)(sat->unk1E - 0x64), sat->unk20, 0x201, 0x201);
    ZakoAI_Type56_SatelliteRemoveCollision_8013E27C(sat);
    ZakoAI_Type56_SatelliteStopLoopSE_8013DA84(sat);
}
