#include "ctx.h"

typedef struct Pos3 {
    s16 x;
    s16 y;
    s16 z;
} Pos3;

typedef struct Entity {
    u8 unk00[0x74];
    Pos3 *unk74;
} Entity;

extern void func_8006AC50(Pos3 *, s32, s32);

void func_801401DC(Entity *arg0) {
    Pos3 sp10;
    Pos3 *temp;

    temp = arg0->unk74;
    sp10.x = temp->x;
    sp10.y = temp->y + 0xDC;
    sp10.z = temp->z;
    func_8006AC50(&sp10, 2, 1);
}
