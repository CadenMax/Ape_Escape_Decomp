#include "ctx.h"

typedef struct Entity {
    u8 unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Entity;

extern void func_80052058(Entity *, s32);
extern void func_80070BD0(void *, s32, s32, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern u32 D_800EC410;
extern u16 D_800AE9D0;

void func_8014173C(Entity *e, s32 mode) {
    u32 temp;

    switch (mode) {
    case 0:
        func_80052058(e, 0xA8);
        break;
    case 1:
        func_80052058(e, 0x17);
        break;
    case 2:
        func_80052058(e, 0xA9);
        break;
    }
    func_80070BD0(&e->unk24, 1, 0, 0xC8);
    if (Player_WithinXZ_80057114(e->unk24, e->unk2C, 0x600) != 0) {
        if (D_800EC410 % 5 != 0) {
            temp = D_800AE9D0 * 5 + 1;
            D_800AE9D0 = temp;
            if (((temp >> 8) & 3) != 0) {
                return;
            }
        }
        Obj_PlaySE_80055424(e, 0x5B);
    }
}
