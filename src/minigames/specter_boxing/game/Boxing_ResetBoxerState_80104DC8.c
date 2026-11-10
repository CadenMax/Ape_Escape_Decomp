#include "ctx.h"
#include "boxer.h"
#include "boxing.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
// Ends here: the 0x48 bytes after it (halfwords 0x20, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x40, then zeros) are not part of it;
// no name, pointer or relocation in any image reaches them.
MATRIX D_8012CC88_identityMatrix = { { { 4096, 0, 0 }, { 0, 4096, 0 }, { 0, 0, 4096 } }, { 0 } };

// Boxing_ResetRound (0 / 1) and Boxing_InitBoxers (0) pass a second argument that this ignores
void Boxing_ResetBoxerState_80104DC8(Boxer *o, s32 unused) {
    s16 i;

    o->stickOutLX = o->stickOutLY = 0;
    o->stickOutRX = o->stickOutRY = 0;
    o->leftGloveX = o->leftGloveZ = 0;
    o->rightGloveX = o->rightGloveZ = 0;
    o->leftGloveVelX = o->leftGloveVelZ = 0;
    o->rightGloveVelX = o->rightGloveVelZ = 0;
    o->headSwayX = o->headSwayY = o->headSwayZ = 0;
    o->headSwayVelX = o->headSwayVelY = o->headSwayVelZ = 0;
    o->clashCooldown[0] = o->clashCooldown[1] = 0;
    o->hitCooldown[0] = o->hitCooldown[1] = 0;
    o->bodyMat = D_8012CC88_identityMatrix;
    o->bodyMatInv = D_8012CC88_identityMatrix;

    for (i = 0; i < 2; i++) {
        o->headPoint[i].vx = o->headPoint[i].vy = o->headPoint[i].vz = 0;
        o->glove[0][i] = o->headPoint[i];
        o->glove[1][i] = o->headPoint[i];
    }

    for (i = 0; i < 17; i++) {
        o->pose[i].vx = 0;
        o->pose[i].vy = 0;
        o->pose[i].vz = 0;
    }

    o->stunTimer = 0;
    o->stunLevel = 0;
    o->downTimer = 0;
    o->damageBuildup = 0;
    o->unk330 = 0;
    o->phase = o->phaseStep = 0;

    for (i = 0; i < 2; i++) {
        o->stickSpin[i] = 0;
        o->stickAngle[i] = 0;
        o->stickAngleVel[i] = 0;
    }

    for (i = 0; i < 8; i++) {
        o->stickLYHistory[i] = o->stickRYHistory[i] = 0;
    }

    o->stickHistoryIndex = 0;
    o->stick[0] = o->stick[1] = o->stick[2] = o->stick[3] = 0;
}
