#include "ctx.h"

typedef struct Entity {
    u8 pad[0xE0];
    u32 unkE0;
} Entity;

extern void Camera_Shake_80048A20(void *arg0);

void func_800553EC(Entity *arg0, void *arg1) {
    if (!((arg0->unkE0 >> 2) & 1)) {
        Camera_Shake_80048A20(arg1);
    }
}
