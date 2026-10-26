#include "ctx.h"
#include "boxing.h"

extern BoxingParticle D_80168970_particles[];
extern s16 D_8012CEC4_particleLife[];
extern s16 D_8012CED4_particleTex[];
extern Tex D_80135EA0_textures[];

void Boxing_ClearParticles_801101FC(void) {
    s16 i;

    for (i = 0; i < 8; i++) {
        D_80168970_particles[i].life = 0;
    }
}

BoxingParticle *Boxing_SpawnParticle_80110244(s16 x, s16 y, s16 z, s16 type, u16 size) {
    BoxingParticle *p;
    Tex *tex;
    u8 c;
    s16 i;

    p = D_80168970_particles;
    for (i = 0; i < 8; i++, p++) {
        if (p->life == 0) {
            break;
        }
    }

    if (i >= 8) {
        return 0;
    }

    p->px = x << 8;
    p->py = y << 8;
    p->pz = z << 8;
    p->pos.vx = x;
    p->pos.vy = y;
    p->pos.vz = z;
    p->vel.vx = 0;
    p->vel.vy = 0;
    p->vel.vz = 0;
    p->type = type;
    tex = &D_80135EA0_textures[D_8012CED4_particleTex[type]];
    p->scale = 0;
    p->tex = tex;
    c = D_8012CEC4_particleLife[type];
    p->size = size;
    p->life = c;
    return p;
}
