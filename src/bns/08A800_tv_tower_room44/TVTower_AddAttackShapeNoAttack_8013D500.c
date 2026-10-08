#include "ctx.h"

extern void TVTower_AddAttackShape_8013D3EC(int a0, int a1, int a2, int a3, int a4);

void TVTower_AddAttackShapeNoAttack_8013D500(int a0, int a1, int a2, s16 a3) {
    TVTower_AddAttackShape_8013D3EC(a0, a1, a2, 0, a3);
}
