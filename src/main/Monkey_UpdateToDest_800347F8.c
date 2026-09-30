#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void func_80030200(void *arg0, void *arg1, s32 arg2);

void Monkey_UpdateToDest_800347F8(void) {
    u16 temp_a1;
    s32 temp_a2;
    void *temp_a0;

    temp_a1 = D_800B4DC8_curMonkey->posY;
    D_800B4DC8_curMonkey->toDest.vx = (s16) (D_800B4DC8_curMonkey->dest.vx - D_800B4DC8_curMonkey->posX);
    temp_a2 = (u16)D_800B4DC8_curMonkey->posZ;
    D_800B4DC8_curMonkey->toDest.vy = (s16) (D_800B4DC8_curMonkey->dest.vy - temp_a1);
    D_800B4DC8_curMonkey->toDest.vz = (s16) (D_800B4DC8_curMonkey->dest.vz - temp_a2);
    temp_a0 = &D_800B4DC8_curMonkey->toDest;
    func_80030200(temp_a0, temp_a0, temp_a2);
}
