#include "ctx.h"
#include "monkey.h"

typedef struct {
    u32 unk0;
    u32 unk4;
} StructAEA20;

extern Monkey *D_800B4DC8_curMonkey;
extern StructAEA20 D_800AEA20_monkeyActionInfo[];
extern MATRIX D_800F47F0_poseMats[];

extern s32 Monkey_LampColour_80039BB0(void);
extern s32 Monkey_IsHitReacting_80033CA0(void);
extern s32 Monkey_IsIdleOrLooking_80033B30(void);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void Effect_DrawGlow_8006AC50(SVECTOR *, s32, s32);

// // Updates lampTex from func_80039BB0 (lampFlash = 10 on change) and calls func_8006AC50 with colour 0/1/2 and a flash flag at head height (bone D_800F47F0_poseMats[6] + 100, or pos for LOD 3+); from Monkey_Draw.
void Monkey_UpdateLamp_80039C58(void) {
    SVECTOR v;
    s32 r;
    s32 a;
    s32 b;

    r = Monkey_LampColour_80039BB0();
    if (D_800B4DC8_curMonkey->lampTex != r) {
        D_800B4DC8_curMonkey->lampFlash = 10;
    }
    D_800B4DC8_curMonkey->lampTex = r;
    switch (r) {
    case 0x1C0:
        a = 1;
        break;
    case 0x380:
        a = 2;
        break;
    case 0:
    default:
        a = 0;
        break;
    }
    if (D_800B4DC8_curMonkey->lampFlash > 0 || ((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->action].unk4 >> 3) & 1)) {
        b = 1;
    } else if (Monkey_IsHitReacting_80033CA0() != 0 || Monkey_IsIdleOrLooking_80033B30() != 0) {
        b = 1;
    } else {
        b = 0;
    }
    switch (D_800B4DC8_curMonkey->lod) {
    case 0:
    case 1:
    case 2:
        v.vx = 0;
        v.vy = 100;
        v.vz = 0;
        func_800300D0(&D_800F47F0_poseMats[6], &v, &v);
        v.vx += D_800F47F0_poseMats[6].t[0];
        v.vy += D_800F47F0_poseMats[6].t[1] + 0xDC;
        v.vz += D_800F47F0_poseMats[6].t[2];
        break;
    case 3:
        v.vx = D_800B4DC8_curMonkey->posX;
        v.vy = D_800B4DC8_curMonkey->posY + 10;
        v.vz = D_800B4DC8_curMonkey->posZ;
        break;
    default:
        v.vx = D_800B4DC8_curMonkey->posX;
        v.vy = D_800B4DC8_curMonkey->posY;
        v.vz = D_800B4DC8_curMonkey->posZ;
        break;
    }
    Effect_DrawGlow_8006AC50(&v, a, b);
    D_800B4DC8_curMonkey->lampFlash--;
}
