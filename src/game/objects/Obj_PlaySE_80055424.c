#include "ctx.h"
#include "roomobj.h"
#include "sound.h"

typedef struct Struct80055424 {
    u8 pad0[0x24];
    u16 posX;                           // object position (low half)
    u8 pad26[2];
    u16 posY;                           // object position (low half)
    u8 pad2A[2];
    u16 posZ;                           // object position (low half)
} Struct80055424;

// Plays sound `se` at object `obj`'s position (+0x24/28/2C) with
// Sound_PlaySEAt. 263 callers.
void Obj_PlaySE_80055424(void *object, s32 se) {
    Struct80055424 *obj = object;
    Vec3u local;
    Vec3u temp;

    temp.x = obj->posX;
    temp.y = obj->posY;
    temp.z = obj->posZ;
    local = temp;
    Sound_PlaySEAt_80087AF8(se, &local);
}
