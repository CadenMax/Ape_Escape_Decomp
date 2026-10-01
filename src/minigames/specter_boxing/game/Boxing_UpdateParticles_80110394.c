#include "ctx.h"

typedef struct {
    s16 x; // 0x00
    s16 y; // 0x02
    s16 z; // 0x04
    s16 unk6; // 0x06
    s16 vx; // 0x08
    s16 vy; // 0x0A
    s16 vz; // 0x0C
    s16 unkE; // 0x0E
    s32 px; // 0x10
    s32 py; // 0x14
    s32 pz; // 0x18
    s32 unk1C; // 0x1C
    u8 mode; // 0x20
    u8 count; // 0x21
    u8 unk22; // 0x22
    u8 out; // 0x23
    s32 unk24; // 0x24
} Unk80168970;

extern Unk80168970 D_80168970_particles[8];

void Boxing_UpdateParticles_80110394(void) {
    Unk80168970 *p;
    s16 i;

    p = D_80168970_particles;
    for (i = 0; i < 8; p++, i++) {
        if (p->count != 0) {
            p->px += p->vx;
            p->x = p->px >> 8;
            p->py += p->vy;
            p->y = p->py >> 8;
            p->pz += p->vz;
            p->z = p->pz >> 8;
            if (p->mode != 3) {
                p->out = p->count + 1;
            } else {
                p->out = 4 - p->count;
            }
            p->count--;
        }
    }
}
