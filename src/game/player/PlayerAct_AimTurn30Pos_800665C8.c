#include "ctx.h"

extern void PlayerAct_AimRightStick_800661F8(void);
extern void ApplyMatrixSV(void *a, void *b, void *c);
extern int D_800AE820_rotY30Pos;
extern int D_800EC314_playerTargetDir;

// Player action 27: PlayerAct_AimRightStick, then rotates targetDir by the matrix D_800AE820_rotY30Pos.
void PlayerAct_AimTurn30Pos_800665C8(void) {
    PlayerAct_AimRightStick_800661F8();
    ApplyMatrixSV(&D_800AE820_rotY30Pos, &D_800EC314_playerTargetDir, &D_800EC314_playerTargetDir);
}
