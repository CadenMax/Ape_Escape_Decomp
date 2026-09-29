#include "ctx.h"

typedef struct Unk8013D8E8 {
    char pad[0x28];
    s32 unk28;
} Unk8013D8E8;

extern s32 D_800EC2C8;
extern void func_80055C20(Unk8013D8E8 *, s32);
extern void func_8013D85C(Unk8013D8E8 *, s32, s32);
extern void Obj_ApplyVelocity_80055510(Unk8013D8E8 *);

void func_8013D8E8(Unk8013D8E8 *arg0) {
    s32 temp;

    func_80055C20(arg0, 0x12);
    temp = arg0->unk28 + 0x100;
    func_8013D85C(arg0, (D_800EC2C8 - temp) >> 3, 0x32);
    Obj_ApplyVelocity_80055510(arg0);
}
