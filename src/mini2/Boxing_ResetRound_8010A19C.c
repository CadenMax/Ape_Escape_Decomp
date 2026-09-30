#include "ctx.h"

typedef struct {
    u8 pad0[0x328];
    s16 unk328;
    u8 pad32A[0x86];
    u8 *unk3B0;
    s16 unk3B4;
    u8 pad3B6[0x6];
    s16 unk3BC;
    u8 pad3BE[0x46A];
} Ent;

extern Ent D_80146380_boxers[2];
extern s32 *D_800BCE80_anims;
extern s16 D_800BCE2A_downCount;
extern s16 D_800BCE28_downTimer;
extern s16 D_800BCEB4_getUpInputLock;
extern s16 D_800BCEC0_scoreBalance;
extern void Boxing_ResetBoxerState_80104DC8(Ent *, s32);
extern void Boxing_ResetCpuTimer_80113174(Ent *, s32);

void Boxing_ResetRound_8010A19C(void) {
    Ent *e = D_80146380_boxers;

    Boxing_ResetBoxerState_80104DC8(e, 0);
    Boxing_ResetCpuTimer_80113174(e, 0);
    e++;
    Boxing_ResetBoxerState_80104DC8(e, 1);
    Boxing_ResetCpuTimer_80113174(e, 0);
    D_800BCE2A_downCount = 0;
    D_800BCE28_downTimer = 0;
    D_800BCEB4_getUpInputLock = 0;
    D_800BCEC0_scoreBalance = 0;
}

void func_8010A204(void) {
}

void func_8010A20C(Ent *e) {
    e->unk328 = 0;
    e->unk3B0 = (u8 *)D_800BCE80_anims + *D_800BCE80_anims;
    e->unk3B4 = 0;
    e->unk3BC = 0;
}
