#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 unk10;
    u8 pad11[0x1B];
    s16 unk2C;
} Ent;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Pnt;

extern int abs(int);

s32 Ground_RampObjHeight_8004F568(Ent *obj, Pnt *pos) {
    s32 limit = 0x48;
    s32 x = obj->unk0;
    s32 px = pos->unk0;
    s32 z = obj->unk4;
    s32 pz = pos->unk8;
    s32 dx = px - x;
    s32 dz = pz - z;
    s32 h;
    s32 h2;
    s32 d;

    if ((obj->unk10 == 0x4A) || (obj->unk10 == 0x4C)) {
        h = obj->unk6;
        if ((abs(dx) > h) || (abs(dz) > limit)) {
            return 0;
        }
        if (obj->unk2C == 0) {
            d = (x + h) - px;
        } else {
            d = px - (x - h);
        }
        return (obj->unkA * 2) + (((obj->unk8 - (obj->unkA * 2)) * d) / (obj->unk6 * 2));
    } else {
        h2 = obj->unk6;
        if ((abs(dz) > h2) || (abs(dx) > limit)) {
            return 0;
        }
        if (obj->unk2C == 0x5A) {
            d = (z + h2) - pz;
        } else {
            d = pz - (z - h2);
        }
        return (obj->unkA * 2) + (((obj->unk8 - (obj->unkA * 2)) * d) / (obj->unk6 * 2));
    }
}
