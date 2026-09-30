#include "ctx.h"

typedef struct Actor {
    char pad[0x10];
    u8 *unk10;
} Actor;

extern MATRIX D_800F48D0;
extern u32 D_801409FC_fxScripts;

extern void func_800300D0(MATRIX *m, void *arg1, SVECTOR *out);
extern void Effect_SpawnFrom_8006974C(s32 id, SVECTOR *pos, void *arg2, s32 arg3);

void ZakoAI_Type56_SatelliteTrail_8013DCC4(Actor *arg0) {
    SVECTOR sp10;

    func_800300D0(&D_800F48D0, arg0->unk10 + 0x2F0, &sp10);
    sp10.vx += D_800F48D0.t[0];
    sp10.vy += D_800F48D0.t[1];
    sp10.vz += D_800F48D0.t[2];
    Effect_SpawnFrom_8006974C(0xCA, &sp10, &D_801409FC_fxScripts, 0);
    Effect_SpawnFrom_8006974C(0xCB, &sp10, &D_801409FC_fxScripts, 0);
}
