#include "ctx.h"
#include "inline_n.h"
#include "gte_extra.h"


typedef struct {
    s16 x;
    s16 y;
    s32 state;
    s32 xy;
} Cursor;

typedef struct {
    s16 x;
    s16 y;
    s16 pad4;
    s16 unk6;
} Target;

extern Cursor D_8013FD70_howToPointer;
extern Target D_8013FD30_powerUps;
extern MATRIX D_800E7980_viewMatrix;

extern s16 Math_StepToward_800463C4(s32, s32, s32);
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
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
        if (D_8013FD30_powerUps.unk6 == 0) {
            D_8013FD70_howToPointer.state = 0;
            return;
        }
        func_8002FB20(&D_800E7980_viewMatrix);
        func_8002FB50(&D_800E7980_viewMatrix);
        sp = (SVECTOR *)0x1F800000;
        sp[4].vz = 0xA40;
        sp[4].vx = D_8013FD30_powerUps.x;
        sp[4].vy = D_8013FD30_powerUps.y;
        gte_ldv0_m(&sp[4]);
        gte_rtps();
        gte_stsxy_m(&sp[4]);
        sp[4].vy += 2;
        D_8013FD70_howToPointer.x = Math_StepToward_800463C4(D_8013FD70_howToPointer.x, sp[4].vx, 8);
        D_8013FD70_howToPointer.y = Math_StepToward_800463C4(D_8013FD70_howToPointer.y, sp[4].vy, 8);
        D_8013FD70_howToPointer.state = state;
        D_8013FD70_howToPointer.xy = *(s32 *)&sp[4];
        break;
    }
    if (state > 0 && prev != state) {
        Sound_PlaySE_800878D0(0x24);
    }
}
