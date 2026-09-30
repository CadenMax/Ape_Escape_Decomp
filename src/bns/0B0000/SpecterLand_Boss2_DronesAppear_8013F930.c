#include "ctx.h"
typedef struct { u8 pad0[0x92]; u8 unk92; u8 pad93[0x9]; s16 unk9C; u8 pad9E[0x2]; } Ent;
extern Ent D_80144AA8_drones[2];
void SpecterLand_Boss2_DronesAppear_8013F930(void) {
    s32 i;
    Ent *p = D_80144AA8_drones;
    for (i = 0; i < 2; i++, p++) {
        p->unk92 = 1;
        p->unk9C = 0;
    }
}
