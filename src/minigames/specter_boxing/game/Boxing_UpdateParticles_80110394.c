#include "ctx.h"
#include "boxing.h"

extern BoxingParticle D_80168970_particles[8];

void Boxing_UpdateParticles_80110394(void) {
    BoxingParticle *p;
    s16 i;

    p = D_80168970_particles;
    for (i = 0; i < 8; p++, i++) {
        if (p->life != 0) {
            p->px += p->vel.vx;
            p->pos.vx = p->px >> 8;
            p->py += p->vel.vy;
            p->pos.vy = p->py >> 8;
            p->pz += p->vel.vz;
            p->pos.vz = p->pz >> 8;

            if (p->type != 3) {
                p->scale = p->life + 1;
            } else {
                p->scale = 4 - p->life;
            }

            p->life--;
        }
    }
}
