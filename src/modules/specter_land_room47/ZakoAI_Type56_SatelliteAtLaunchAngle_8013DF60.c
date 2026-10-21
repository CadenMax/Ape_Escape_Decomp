#include "ctx.h"
#include "amusec1boss.h"

typedef struct Type56LaunchDir {
    u8 unk00[0x24];
    s32 posX;                           // Zako.posX of type 0x56
    u8 unk28[4];
    s32 posZ;                           // Zako.posZ of type 0x56
    u8 unk30[0x92];
    s16 launchDirX;                     // launch direction x (Zako.scaleX reused: rcos(heading + 0xC00), ZakoAI_Type56_UpdateLaunchDir_8013EBC0)
    s16 unkC4;
    s16 launchDirZ;                     // launch direction z (Zako.scaleZ reused: rsin(heading + 0xC00), ZakoAI_Type56_UpdateLaunchDir_8013EBC0)
} Type56LaunchDir;

extern void VectorNormalSS(SVECTOR *a, SVECTOR *b);

s32 ZakoAI_Type56_SatelliteAtLaunchAngle_8013DF60(Type56Satellite *sat, Type56LaunchDir *boss) {
    SVECTOR dir;
    s32 dx;
    s32 dz;
    s32 dot;

    dx = sat->posX - boss->posX;
    dz = sat->posZ - boss->posZ;
    dir.vy = 0;
    dir.vx = dx;
    dir.vz = dz;
    VectorNormalSS(&dir, &dir);
    dot = (dir.vx * boss->launchDirX) + (dir.vz * boss->launchDirZ);
    if (dot < 0) {
        dot += 0xFFF;
    }

    return ((dot >> 0xC) < 0xF77) ^ 1;
}
