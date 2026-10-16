#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void VectorNormalSS(void *arg0, void *arg1, s32 arg2);

void Monkey_UpdateToDest_800347F8(void) {
    u16 posY;
    s32 posZ;
    void *dir;

    posY = D_800B4DC8_curMonkey->posY;
    D_800B4DC8_curMonkey->toDest.vx = (s16) (D_800B4DC8_curMonkey->dest.vx - D_800B4DC8_curMonkey->posX);
    posZ = (u16)D_800B4DC8_curMonkey->posZ;
    D_800B4DC8_curMonkey->toDest.vy = (s16) (D_800B4DC8_curMonkey->dest.vy - posY);
    D_800B4DC8_curMonkey->toDest.vz = (s16) (D_800B4DC8_curMonkey->dest.vz - posZ);
    dir = &D_800B4DC8_curMonkey->toDest;
    VectorNormalSS(dir, dir, posZ);
}
