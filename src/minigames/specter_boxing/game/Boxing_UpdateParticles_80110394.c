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
    u8 type;                            // particle type: indexes D_8012CEC4_particleLife and D_8012CED4_particleTex; type 3 grows instead of shrinking
    u8 life;                            // frames left, from D_8012CEC4_particleLife[type]; 0 = free slot
    u8 unk22; // 0x22
    u8 scale;                           // size multiplier: life + 1, or 4 - life for type 3
    s32 unk24; // 0x24
} Unk80168970;

extern Unk80168970 D_80168970_particles[8];

void Boxing_UpdateParticles_80110394(void) {
    Unk80168970 *p;
    s16 i;

    p = D_80168970_particles;
    for (i = 0; i < 8; p++, i++) {
        if (p->life != 0) {
            p->px += p->vx;
            p->x = p->px >> 8;
            p->py += p->vy;
            p->y = p->py >> 8;
            p->pz += p->vz;
            p->z = p->pz >> 8;

            if (p->type != 3) {
                p->scale = p->life + 1;
            } else {
                p->scale = 4 - p->life;
            }

            p->life--;
        }
    }
}
