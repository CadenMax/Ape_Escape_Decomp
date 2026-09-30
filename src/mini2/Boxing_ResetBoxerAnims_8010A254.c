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

static inline void init(Ent *e) {
    e->unk328 = 0;
    e->unk3B0 = (u8 *)D_800BCE80_anims + *D_800BCE80_anims;
    e->unk3B4 = 0;
    e->unk3BC = 0;
}

void Boxing_ResetBoxerAnims_8010A254(void) {
    init(&D_80146380_boxers[0]);
    init(&D_80146380_boxers[1]);
}
