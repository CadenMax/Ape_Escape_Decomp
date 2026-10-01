#include "ctx.h"
#include "monkey.h"

typedef struct {
    u8 pad00[0x24];
    u16 unk24;
} StructB;

extern Monkey *D_800B4DC8_curMonkey;
extern StructB *Collision_GetShape_800721D0(s32 arg0);

s32 Monkey_HitPower_800412A0(void) {
    StructB *shape;

    shape = Collision_GetShape_800721D0(D_800B4DC8_curMonkey->contact & 0xFFF);
    return shape->unk24 & 0xF0;
}
