#include "ctx.h"

typedef struct Entity {
    u8 pad[0x80];
    u8 unk80;
} Entity;

extern s32 D_80145D20;
extern u16 D_800AE9D0;
extern void Obj_Countdown_800558AC(Entity *arg0, s32 arg1);

void func_80141A38(Entity *arg0) {
    u16 temp;

    arg0->unk80 = 2;
    if (D_80145D20 == 2) {
        temp = (D_800AE9D0 * 5) + 1;
        D_800AE9D0 = temp;
        Obj_Countdown_800558AC(arg0, (temp >> 8) % 10);
    } else {
        temp = (D_800AE9D0 * 5) + 1;
        D_800AE9D0 = temp;
        Obj_Countdown_800558AC(arg0, temp >> 11);
    }
}
