#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern s32 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);
extern void Monkey_Land_80035DF8(void);

void MonkeyAct_Fall_8003FCF8(void) {
    Monkey *m;
    s32 y;
    s32 ground;

    m = D_800B4DC8_curMonkey;
    y = m->hopBaseY + (m->actionTimer * 6) * m->actionTimer;
    m->posY = y;
    ground = Ground_GetHeight_80043420(m->posX, y + 0x32, m->posZ);
    if (ground < m->posY) {
        Monkey_Land_80035DF8();
        D_800B4DC8_curMonkey->posY = ground;
    }

    D_800B4DC8_curMonkey->actionTimer++;
}
