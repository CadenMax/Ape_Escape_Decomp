#include "ctx.h"
#include "amusec1boss.h"

typedef struct Type56LaunchDir {
    u8 unk00[0x24];
    s32 unk24;
    u8 unk28[4];
    s32 unk2C;
    u8 unk30[0x92];
    s16 unkC2;
    s16 unkC4;
    s16 unkC6;
} Type56LaunchDir;

extern void func_80030200(SVECTOR *a, SVECTOR *b);

s32 ZakoAI_Type56_SatelliteAtLaunchAngle_8013DF60(Type56Satellite *sat, Type56LaunchDir *boss) {
    SVECTOR dir;
    s32 dx;
    s32 dz;
    s32 dot;

    dx = sat->posX - boss->unk24;
    dz = sat->posZ - boss->unk2C;
    dir.vy = 0;
    dir.vx = dx;
    dir.vz = dz;
    func_80030200(&dir, &dir);
    dot = (dir.vx * boss->unkC2) + (dir.vz * boss->unkC6);
    if (dot < 0) {
        dot += 0xFFF;
    }
    return ((dot >> 0xC) < 0xF77) ^ 1;
}
