#include "ctx.h"

typedef struct {
    u8 pad0[0x54];
    MATRIX m54;
    u8 pad74[0x20];
    MATRIX m94;
    u8 padB4[0x40];
    MATRIX mF4;
    MATRIX m114;
    u8 pad134[0x80];
    MATRIX m1B4;
    MATRIX m1D4;
    u8 pad1F4[0xE8];
    SVECTOR a;
    SVECTOR a0;
    SVECTOR b;
    SVECTOR b0;
    SVECTOR c;
    SVECTOR c0;
    SVECTOR d;
    SVECTOR e;
    SVECTOR f;
    u8 pad324[0x7E];
    s16 unk3A2;
} Obj;

extern SVECTOR D_8012CE4C_targetHitPointOffsets[];
extern SVECTOR D_8012CE34_hitPointOffsets[];
extern void func_8011CB08(MATRIX *, SVECTOR *, SVECTOR *);

void Boxing_UpdateBodyPoints_8010B960(Obj *p) {
    SVECTOR unused[2];

    p->a0 = p->a;
    p->b0 = p->b;
    p->c0 = p->c;
    if (p->unk3A2 >= 0x14) {
        func_8011CB08(&p->m94, &D_8012CE4C_targetHitPointOffsets[0], &p->a);
        p->b.vx = p->b.vy = p->b.vz = 0;
        p->c.vx = p->c.vy = p->c.vz = 0;
        p->a.vx += p->m94.t[0];
        p->a.vy += p->m94.t[1];
        p->a.vz += p->m94.t[2];
        func_8011CB08(&p->m54, &D_8012CE4C_targetHitPointOffsets[1], &p->e);
        p->e.vx += p->m54.t[0];
        p->e.vz += p->m54.t[2];
        p->f = p->e;
    } else {
        func_8011CB08(&p->m94, &D_8012CE34_hitPointOffsets[0], &p->a);
        p->a.vx += p->m94.t[0];
        p->a.vy += p->m94.t[1];
        p->a.vz += p->m94.t[2];
        func_8011CB08(&p->mF4, &D_8012CE34_hitPointOffsets[1], &p->b);
        p->b.vx += p->mF4.t[0];
        p->b.vy += p->mF4.t[1];
        p->b.vz += p->mF4.t[2];
        func_8011CB08(&p->m114, &D_8012CE34_hitPointOffsets[1], &p->c);
        p->c.vx += p->m114.t[0];
        p->c.vy += p->m114.t[1];
        p->c.vz += p->m114.t[2];
        func_8011CB08(&p->m1B4, &D_8012CE34_hitPointOffsets[2], &p->e);
        p->e.vx += p->m1B4.t[0];
        p->e.vz += p->m1B4.t[2];
        func_8011CB08(&p->m1D4, &D_8012CE34_hitPointOffsets[2], &p->f);
        p->f.vx += p->m1D4.t[0];
        p->f.vz += p->m1D4.t[2];
    }
    p->d.vx = p->m54.t[0];
    p->d.vy = p->m54.t[1];
    p->d.vz = p->m54.t[2];
}
