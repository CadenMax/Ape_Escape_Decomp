#include "ctx.h"
#include "galaxymonkey.h"
#include "inline_n.h"
#include "gte_extra.h"


extern GalaxyPointer D_8013FD70_howToPointer;
extern GalaxyPowerUp D_8013FD30_powerUps[5];
extern MATRIX D_800E7980_viewMatrix;

extern s16 Math_StepToward_800463C4(s32, s32, s32);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void Sound_PlaySE_800878D0(s32);

void GalaxyMonkey_HowToMovePointer_8013D07C(s32 state) {
    s32 prev = D_8013FD70_howToPointer.state;
    SVECTOR *sp;

    switch (state) {
    case 0:
        D_8013FD70_howToPointer.x = 0;
        D_8013FD70_howToPointer.y = 0xBE;
        D_8013FD70_howToPointer.state = state;
        break;
    case 1:
        D_8013FD70_howToPointer.x = Math_StepToward_800463C4(D_8013FD70_howToPointer.x, 0x94, 8);
        D_8013FD70_howToPointer.y = Math_StepToward_800463C4(D_8013FD70_howToPointer.y, 0xBE, 8);
        D_8013FD70_howToPointer.state = state;
        break;
    case 2:
        D_8013FD70_howToPointer.x = Math_StepToward_800463C4(D_8013FD70_howToPointer.x, 0xEC, 8);
        D_8013FD70_howToPointer.y = Math_StepToward_800463C4(D_8013FD70_howToPointer.y, 0xBE, 8);
        D_8013FD70_howToPointer.state = state;
        break;
    case 3:
        if (D_8013FD30_powerUps[0].kind == 0) {
            D_8013FD70_howToPointer.state = 0;
            return;
        }

        SetRotMatrix(&D_800E7980_viewMatrix);
        SetTransMatrix(&D_800E7980_viewMatrix);
        sp = (SVECTOR *)0x1F800000;
        sp[4].vz = 0xA40;
        sp[4].vx = D_8013FD30_powerUps[0].x;
        sp[4].vy = D_8013FD30_powerUps[0].y;
        gte_ldv0_m(&sp[4]);
        gte_rtps();
        gte_stsxy_m(&sp[4]);
        sp[4].vy += 2;
        D_8013FD70_howToPointer.x = Math_StepToward_800463C4(D_8013FD70_howToPointer.x, sp[4].vx, 8);
        D_8013FD70_howToPointer.y = Math_StepToward_800463C4(D_8013FD70_howToPointer.y, sp[4].vy, 8);
        D_8013FD70_howToPointer.state = state;
        D_8013FD70_howToPointer.powerUp.w = *(s32 *)&sp[4];
        break;
    }

    if (state > 0 && prev != state) {
        Sound_PlaySE_800878D0(0x24);
    }
}
