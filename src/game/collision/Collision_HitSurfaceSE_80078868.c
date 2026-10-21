#include "ctx.h"

extern s32 RoomObj_SurfaceSoundId_8005BBB8(s32);

// Collision_UpdateAttack's surface sound: 0x29 (none) for body type 3 or for surfaces RoomObj_SurfaceSoundId_8005BBB8 maps to < 0 or 0x80-0x82, else that sound id.
s32 Collision_HitSurfaceSE_80078868(s16 bodyType, s16 surface) {
    s32 se;

    if (bodyType == 3 || (se = RoomObj_SurfaceSoundId_8005BBB8(surface)) < 0 || se == 0x80 ||
        se == 0x82 || se == 0x81) {
        return 0x29;
    }

    return se;
}
