#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

extern void Monkey_UpdateToDest_800347F8(void);
extern s32 Monkey_IsJumping_80033C54(void);
extern s32 Monkey_InNodeAnim_80033C00(void);
extern void VectorNormalSS(s16 *a, s16 *b);

void Monkey_FaceDest_80034854(void) {
    Monkey *p;
    u8 state;

    Monkey_UpdateToDest_800347F8();

    if (Monkey_IsJumping_80033C54() != 0) {
        return;
    }

    if (D_800B4DC8_curMonkey->action == 9) {
        return;
    }

    if (Monkey_InNodeAnim_80033C00() != 0) {
        return;
    }

    p = D_800B4DC8_curMonkey;
    state = p->action;
    if (state == 0x29 || state == 0x2B) {
        return;
    }

    p->dir.vy = 0;
    p->dir.vx = p->toDest.vx;
    p->dir.vz = p->toDest.vz;
    VectorNormalSS(&p->dir.vx, &p->dir.vx);
}
