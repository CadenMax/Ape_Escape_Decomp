#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Actor8013FEF8 {
    u8 pad[0x74];
    Vec3s *pos;
} Actor8013FEF8;

extern void func_8006AC50(Vec3s *arg0, s32 arg1, s32 arg2);

void func_8013FEF8(Actor8013FEF8 *arg0) {
    Vec3s sp10;
    Vec3s *pos;

    pos = arg0->pos;
    sp10.x = pos->x;
    sp10.y = pos->y + 0xDC;
    sp10.z = pos->z;
    func_8006AC50(&sp10, 2, 0);
}
