#include "ctx.h"

extern void PlayerAct_AimRightStick_800661F8(void);
extern void ApplyMatrixSV(void *a0, void *a1, void *a2);
extern int D_800AE840_rotY30Neg;
extern int D_800EC314_playerTargetDir;

// Player action 26: PlayerAct_AimRightStick, then rotates targetDir (D_800EC314_playerTargetDir) by the matrix D_800AE840_rotY30Neg.
void PlayerAct_AimTurn30Neg_80066590(void) {
    PlayerAct_AimRightStick_800661F8();
    ApplyMatrixSV(&D_800AE840_rotY30Neg, &D_800EC314_playerTargetDir, &D_800EC314_playerTargetDir);
}
