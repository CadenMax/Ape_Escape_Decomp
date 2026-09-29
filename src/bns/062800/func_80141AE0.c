#include "ctx.h"

typedef struct Entity {
    char pad0[0x80];
    u8 unk80;
    char pad81[0x1F];
    s16 unkA0;
    char padA2[0x26];
    u8 unkC8;
    u8 unkC9;
    char padCA[0x16];
    u32 unkE0;
} Entity;

extern s32 D_80145D20;
extern u16 D_800AE9D0;

extern void func_801419DC(Entity *);
extern void func_80141A38(Entity *);
extern void func_8014198C(Entity *);
extern void func_8014194C(Entity *);
extern void func_8014183C(Entity *);
extern s32 Obj_Countdown_800558AC(Entity *, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);

void func_80141AE0(Entity *arg0) {
    u16 temp;

    if (!((arg0->unkE0 >> 3) & 1)) {
        arg0->unkA0 = 0;
        arg0->unkC8 = 5;
        func_801419DC(arg0);
        arg0->unkE0 |= 8;
    }

    switch (arg0->unk80) {
    case 1:
        if (D_80145D20 != 0) {
            func_80141A38(arg0);
        }
        break;
    case 2:
        temp = (D_800AE9D0 * 5) + 1;
        D_800AE9D0 = temp;
        if (((temp >> 8) % 5) == 0) {
            func_8014198C(arg0);
        }
        if (D_80145D20 == 0) {
            arg0->unk80 = 1;
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 3;
            Obj_Countdown_800558AC(arg0, 4);
            Obj_PlaySE_80055424(arg0, 0x78);
            func_8014183C(arg0);
        }
        break;
    case 3:
        if (arg0->unkC9 != 0) {
            func_8014194C(arg0);
            arg0->unkC9--;
            if (arg0->unkC9 == 0) {
                func_80141A38(arg0);
            }
        }
        if (D_80145D20 == 0) {
            arg0->unk80 = 1;
        }
        break;
    }
}
