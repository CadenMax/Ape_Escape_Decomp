#include "ctx.h"

typedef struct {
    u16 x, y, z;
} Vec16_3;

typedef struct {
    u8 pad0[0x24];
    u16 posX;                           // object position (low half)
    u8 pad26[2];
    u16 posY;                           // object position (low half)
    u8 pad2A[2];
    u16 posZ;                           // object position (low half)
} Struct80055424;

extern void Sound_PlaySEAt_80087AF8(s32, Vec16_3 *);

// Plays sound `se` at object `obj`'s position (+0x24/28/2C) with
// Sound_PlaySEAt. 263 callers.
void Obj_PlaySE_80055424(Struct80055424 *obj, s32 se) {
    Vec16_3 local;
    Vec16_3 temp;

    temp.x = obj->posX;
    temp.y = obj->posY;
    temp.z = obj->posZ;
    local = temp;
    Sound_PlaySEAt_80087AF8(se, &local);
}
