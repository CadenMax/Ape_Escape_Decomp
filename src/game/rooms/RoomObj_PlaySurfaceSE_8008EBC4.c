#include "ctx.h"
#include "game.h"

typedef struct {
    u16 x, y, z;
} Vec16_3;

typedef struct {
    u8 pad[0x16];
    u16 surface;                        // RoomObj.surface (include/roomobj.h:31)
} UnkStruct8008EBC4;

extern s32 RoomObj_SurfaceSoundId_8005BBB8(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Sound_PlaySEAt_80087AF8(s32, Vec16_3 *);
extern Game D_800EC410_game;

s32 RoomObj_PlaySurfaceSE_8008EBC4(UnkStruct8008EBC4 *obj) {
    s32 se;

    se = RoomObj_SurfaceSoundId_8005BBB8(obj->surface);
    if (se >= 0) {
        if (D_800EC410_game.freezeFlags & 1) {
            Sound_PlaySE_800878D0(se);
        } else {
            Sound_PlaySEAt_80087AF8(se, (Vec16_3 *)obj);
        }
    }

    return 0;
}
