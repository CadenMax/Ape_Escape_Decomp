#include "ctx.h"

typedef struct Unk801380E8 {
    u8 unk0[4];
    u8 active;                          // 0 = free particle slot
    u8 unk5[7];
} Unk801380E8;

extern Unk801380E8 D_801380E8_particles[];

void Credits_ClearParticles_80136E58(void) {
    s32 i;
    Unk801380E8 *p;

    i = 0x5F;
    p = D_801380E8_particles;
    do {
        p->active = 0;
        i--;
        p++;
    } while (i >= 0);
}
