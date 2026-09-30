#include "ctx.h"

typedef struct Slot {
    u8 pad0[0x14];
    u8 active;
    u8 unk15;
    u8 pad16[2];
    s16 unk18;
    u8 pad1A[2];
    u8 *unk1C;
    u8 *unk20;
    u8 pad24[8];
} Slot;

typedef struct State {
    u8 pad0[0xF];
    u8 unkF;
} State;

extern Slot D_801452E0_beams[];
extern State D_80144BE8_bossCtl;
extern void SpecterLand_Boss2_SpawnChargeSparks_8013E098();
extern void Sound_PlaySE_800878D0(s32);

void SpecterLand_Boss2_FireBeam_8013E81C(u8 *arg0, u8 arg1) {
    Slot *s;
    s32 i;

    s = D_801452E0_beams;
    for (i = 3; i >= 0; i--, s++) {
        if (s->active == 0) {
            s->active = 1;
            s->unk15 = arg1;
            s->unk18 = 0x40;
            s->unk1C = arg0 + 0x74;
            s->unk20 = arg0 + 0x7C;
            SpecterLand_Boss2_SpawnChargeSparks_8013E098();
            if (D_80144BE8_bossCtl.unkF != 1 || s->unk15 != 0) {
                Sound_PlaySE_800878D0(0x92);
            }
            return;
        }
    }
}
