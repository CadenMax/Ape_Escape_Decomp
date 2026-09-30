#include "ctx.h"

typedef struct {
    char unk0[8];
} Struct8;

extern Struct8 T_801419E0;
extern void D_80141BB8_jetRing;
extern void Effect_SpawnRings_800702E4(int arg0, void *arg1, int arg2, int arg3, Struct8 *arg4);

void ZakoAI_Type3F_EmitJet_8013E97C(int arg0) {
    Struct8 sp18;

    sp18 = T_801419E0;
    Effect_SpawnRings_800702E4(arg0, &D_80141BB8_jetRing, 1, 0, &sp18);
}
