#include "ctx.h"

typedef struct Entity {
    char pad0[0x24];
    s16 unk24;
    s16 unk26;
    u16 unk28;
    s16 unk2A;
    s16 unk2C;
    char pad2E[0x50 - 0x2E];
    u32 unk50;
    char pad54[0x80 - 0x54];
    s8 unk80;
    char pad81[0xB4 - 0x81];
    s32 unkB4;
} Entity;

extern s32 func_8005830C(Entity *, s32);
extern void func_80051E54(Entity *);
extern s32 func_80058240(Entity *, s32, s32, s32, s32, s32, s32);

void func_8014045C(Entity *arg0) {
    u32 temp;

    temp = arg0->unk50 >> 0x1C;
    if ((temp == 0xB) || (temp == 1) || (func_8005830C(arg0, 0) == 6)) {
        arg0->unk80 = 3;
        func_80051E54(arg0);
    }
    arg0->unkB4 = func_80058240(arg0, 0x190, arg0->unk24, (s16) (arg0->unk28 - 0x190), arg0->unk2C, 0xA01, 0x200);
}
