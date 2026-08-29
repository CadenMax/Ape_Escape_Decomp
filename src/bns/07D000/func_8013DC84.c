#include "ctx.h"

typedef struct {
    u16 x;
    u16 y;
    u16 z;
} Vec3u16;

typedef struct {
    u8 pad[0x74];
    Vec3u16 *unk74;
} Entity;

extern void func_8006AC50(Vec3u16 *arg0, s32 arg1, s32 arg2);

void func_8013DC84(Entity *arg0) {
    Vec3u16 sp10;
    Vec3u16 *ptr;

    ptr = arg0->unk74;
    sp10.x = ptr->x;
    sp10.y = ptr->y + 0xDC;
    sp10.z = ptr->z;
    func_8006AC50(&sp10, 2, 1);
}
