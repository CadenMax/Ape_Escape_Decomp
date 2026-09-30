#include "ctx.h"

extern s32 RoomObj_SurfaceSoundId_8005BBB8(s32);

// Collision_UpdateAttack's surface sound: 0x29 (none) for body type 3 or for surfaces RoomObj_SurfaceSoundId_8005BBB8 maps to < 0 or 0x80-0x82, else that sound id.
s32 Collision_HitSurfaceSE_80078868(s16 arg0, s16 arg1) {
    s32 ret;

    if (arg0 == 3 || (ret = RoomObj_SurfaceSoundId_8005BBB8(arg1)) < 0 || ret == 0x80 ||
        ret == 0x82 || ret == 0x81) {
        return 0x29;
    }
    return ret;
}
