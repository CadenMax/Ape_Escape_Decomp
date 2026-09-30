#include "ctx.h"
#include "monkey.h"

typedef struct {
    u16 x, y, z;
} Vec16_3;

extern Monkey *D_800B4DC8_curMonkey;
extern s32 Monkey_SetAction_80033240(s32 a);
extern void Sound_PlaySEAt_80087AF8(s32, Vec16_3 *);

void Monkey_Land_80035DF8(void) {
    Vec16_3 sp10;
    Monkey *p;

    p = D_800B4DC8_curMonkey;
    Monkey_SetAction_80033240(0x30);
    if (!((p->flags.w >> 0x15) & 1)) {
        sp10.x = D_800B4DC8_curMonkey->posX;
        sp10.y = D_800B4DC8_curMonkey->posY;
        sp10.z = D_800B4DC8_curMonkey->posZ;
        Sound_PlaySEAt_80087AF8(0x4E, &sp10);
        p->unk158 = 0x32;
        p->flags.w |= 0x200000;
    }
}
