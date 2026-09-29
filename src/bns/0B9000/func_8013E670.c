#include "ctx.h"

typedef struct Point8 {
    u16 x;
    u16 y;
    u16 z;
    u16 w;
} Point8;

typedef struct Actor {
    u8 pad00[0x24];
    u16 unk24;
    u8 pad26[0x2C - 0x26];
    u16 unk2C;
    u8 pad2E[0x8E - 0x2E];
    u8 unk8E;
    u8 unk8F;
    Point8 *unk90;
    u16 unk94;
    u16 unk96;
    u16 unk98;
    u16 unk9A;
    u16 unk9C;
    u8 padA0[0xB0 - 0x9E];
    s16 unkB0;
} Actor;

extern u8 func_8013E494(void);
extern void func_80030200(u16 *a, u16 *b);
extern void Obj_TurnToward_8005687C(Actor *a, s16 b, s16 c, s32 d, s32 e);

void func_8013E670(Actor *arg0, s32 arg1) {
    u8 temp_v0;
    u16 *temp_a0;
    Point8 *temp_a1;

    temp_v0 = func_8013E494();
    arg0->unk8E = temp_v0;
    temp_a1 = arg0->unk90 + (temp_v0 & 0xFF);
    arg0->unk94 = temp_a1->x - arg0->unk24;
    temp_a0 = &arg0->unk94;
    arg0->unk96 = temp_a1->y - arg0->unk9C;
    arg0->unk98 = temp_a1->z - arg0->unk2C;
    func_80030200(temp_a0, temp_a0);
    if (arg1 != 0) {
        Obj_TurnToward_8005687C(arg0, -arg0->unk94, -arg0->unk98, 0, arg0->unkB0);
    } else {
        Obj_TurnToward_8005687C(arg0, arg0->unk94, arg0->unk98, 0, arg0->unkB0);
    }
}
