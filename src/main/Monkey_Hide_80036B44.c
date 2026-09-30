#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void Monkey_CollisionOff_80033088(void *arg0);
extern void Monkey_SpawnPuff_800392BC(void);

void Monkey_Hide_80036B44(void) {
    D_800B4DC8_curMonkey->popStep = 0;
    D_800B4DC8_curMonkey->flags.w = (s32) (((D_800B4DC8_curMonkey->flags.w | 0x40000000) & 0xFFFCFFFF) | 0x20000);
    Monkey_CollisionOff_80033088(D_800B4DC8_curMonkey);
    Monkey_SpawnPuff_800392BC();
}
