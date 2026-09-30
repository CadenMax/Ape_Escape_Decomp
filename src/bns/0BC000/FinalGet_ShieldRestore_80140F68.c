#include "ctx.h"

typedef struct Unk80140F68 {
    char pad[0x8E];
    s16 unk8E;
    s16 unk90;
    s16 unk92;
} Unk80140F68;

extern void Effect_SpawnZigzag_80070BD0(void *, int, int, int);
extern void FinalGet_EffectBurst_8013DFB0(void *);
extern void FinalGet_ChargeLinesSpawn_8013EEC0(Unk80140F68 *, int);
extern void Camera_Shake_80048A20(int);
extern void Sound_PlaySE_800878D0(int);

void FinalGet_ShieldRestore_80140F68(Unk80140F68 *arg0, void *arg1) {
    s32 i;

    i = 3;
    do {
        Effect_SpawnZigzag_80070BD0(arg1, 0, 0x101, 0x800);
        i -= 1;
    } while (i > 0);
    FinalGet_EffectBurst_8013DFB0(arg1);
    arg0->unk92 = 0xF;
    arg0->unk8E = 0x1E;
    FinalGet_ChargeLinesSpawn_8013EEC0(arg0, 0);
    Camera_Shake_80048A20(1);
    Sound_PlaySE_800878D0(0x27);
    Sound_PlaySE_800878D0(0x92);
}
