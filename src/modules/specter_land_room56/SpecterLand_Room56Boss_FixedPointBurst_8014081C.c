#include "ctx.h"

typedef struct {
    char unk0[8];
} Unk8;

extern Unk8 D_80143C7C_burstPoint;
extern u8 D_80143F00_effectScripts[];

extern void Effect_SpawnFrom_8006974C(s32, void *, void *, s32);
extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32);

// Burst of 20 effect-0xCA particles (D_80143F00_effectScripts template) at the fixed point D_80143C7C_burstPoint, Camera_Shake(1), SE 0x28 and 0x80. Callers: StartDroneAttack, Update (on a random half of the phase-1 attack picks, and at timer 0x14 of the arm-exposed state 10) and UpdatePhase2 (each charge start in states 0 and 2, and state 4 -> 5).
void SpecterLand_Room56Boss_FixedPointBurst_8014081C(void) {
    Unk8 pos;
    s32 i;

    pos = D_80143C7C_burstPoint;

    for (i = 0; i < 20; i++) {
        Effect_SpawnFrom_8006974C(0xCA, &pos, D_80143F00_effectScripts, 0);
    }

    Camera_Shake_80048A20(1);
    Sound_PlaySE_800878D0(0x28);
    Sound_PlaySE_800878D0(0x80);
}
