#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
    s16 unk8;
    s16 d;
    u8 padC[4];
    u8 type;
} Obj;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Pos;

s32 Ground_CurvedRampQuadrant_8004FCAC(Obj *o, Pos *p, s32 m, s16 *out) {
    s32 w = o->w;
    s32 d = o->d;
    s32 w2 = w + m;
    s32 d2 = d + m;

    switch (o->type) {
    case 0x46:
        if (o->x + w < p->x || p->x < o->x - w2 || o->z + d < p->z || p->z < o->z - d2) {
            return -1;
        }

        out[0] = 0x800;
        out[1] = 0xC00;
        break;
    case 0x47:
        if (o->x + w < p->x || p->x < o->x - w2 || o->z + d2 < p->z || p->z < o->z - d) {
            return -1;
        }

        out[0] = 0x400;
        out[1] = 0x800;
        break;
    case 0x48:
        if (o->x + w2 < p->x || p->x < o->x - w || o->z + d2 < p->z || p->z < o->z - d) {
            return -1;
        }

        out[0] = 0;
        out[1] = 0x400;
        break;
    case 0x49:
        if (o->x + w2 < p->x || p->x < o->x - w || o->z + d < p->z || p->z < o->z - d2) {
            return -1;
        }

        out[0] = 0xC00;
        out[1] = 0;
        break;
    default:
        return 0;
    }

    return 0;
}
