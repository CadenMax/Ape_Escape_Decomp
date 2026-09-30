#include "ctx.h"

typedef struct Entity {
    u8 pad0[0x18];
    u16 unk18;
    u8 pad1A[0x1C];
    s16 unk36;
} Entity;

extern s16 Sound_PlayLoopedTracked_80088590(s32 arg0, s32 arg1);
extern s16 D_801434C0_rollSEA[2];
extern s16 D_801434C4_rollSEB[2];
extern s32 D_800E7940_rideCar[16];
extern s16 D_800B4E70[2];

s16 SpecterLand_RideRunEmpty_80140374(Entity *e) {
    e->unk36 = 4;
    e->unk18 = (e->unk18 & 0xFFF0) | 2;
    D_801434C0_rollSEA[0] = Sound_PlayLoopedTracked_80088590(0, 0x50AD);
    D_801434C0_rollSEA[1] = 1;
    D_801434C4_rollSEB[0] = Sound_PlayLoopedTracked_80088590(0, 0x50AE);
    D_801434C4_rollSEB[1] = 1;
    D_800E7940_rideCar[0] = 0;
    D_800E7940_rideCar[2] = 0;
    D_800E7940_rideCar[1] = 0;
    D_800E7940_rideCar[3] = 0;
    D_800E7940_rideCar[5] = 0;
    D_800E7940_rideCar[4] = 0;
    D_800E7940_rideCar[6] = 0;
    D_800E7940_rideCar[13] = 0;
    D_800B4E70[0] = 0x1000;
    D_800B4E70[1] = 0x1000;
    return D_801434C0_rollSEA[0];
}
