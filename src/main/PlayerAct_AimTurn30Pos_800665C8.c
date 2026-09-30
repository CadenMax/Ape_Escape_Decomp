#include "ctx.h"

extern void PlayerAct_AimRightStick_800661F8(void);
extern void func_800300D0(void *a, void *b, void *c);
extern int D_800AE820_rotY30Pos;
extern int D_800EC314_playerTargetDir;

// Player action 27: PlayerAct_AimRightStick, then rotates unk74 by the matrix D_800AE820_rotY30Pos.
void PlayerAct_AimTurn30Pos_800665C8(void) {
    PlayerAct_AimRightStick_800661F8();
    func_800300D0(&D_800AE820_rotY30Pos, &D_800EC314_playerTargetDir, &D_800EC314_playerTargetDir);
}
