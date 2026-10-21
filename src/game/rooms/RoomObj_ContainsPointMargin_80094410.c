#include "ctx.h"

typedef struct Box {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
    s16 h;
    s16 d;
} Box;

typedef struct Pos {
    s32 x;
    s32 y;
    s32 z;
} Pos;

s32 RoomObj_ContainsPointMargin_80094410(Box *b, Pos *p, s16 mx, s16 mz) {
    if (b->x + b->w + mx >= p->x && p->x >= b->x - b->w - mx && b->z + b->d + mz >= p->z &&
        p->z >= b->z - b->d - mz && p->y >= b->y - b->h && b->y >= p->y) {
        return 1;
    }

    return 0;
}
