#include "ctx.h"

typedef struct Unk8013E034 {
    u8 unk00[0x24];
    s32 unk24;
    u8 unk28[4];
    s32 unk2C;
    u8 unk30[0x92];
    s16 unkC2;
    s16 unkC4;
    s16 unkC6;
} Unk8013E034;

extern void func_80030200(SVECTOR *a, SVECTOR *b);

s32 ZakoAI_Type56_SatelliteAtLaunchAngle_8013DF60(Unk8013E034 *arg0, Unk8013E034 *arg1) {
    SVECTOR sp10;
    s32 dx;
    s32 dz;
    s32 var_v0;

    dx = arg0->unk24 - arg1->unk24;
    dz = arg0->unk2C - arg1->unk2C;
    sp10.vy = 0;
    sp10.vx = dx;
    sp10.vz = dz;
    func_80030200(&sp10, &sp10);
    var_v0 = (sp10.vx * arg1->unkC2) + (sp10.vz * arg1->unkC6);
    if (var_v0 < 0) {
        var_v0 += 0xFFF;
    }
    return ((var_v0 >> 0xC) < 0xF77) ^ 1;
}
