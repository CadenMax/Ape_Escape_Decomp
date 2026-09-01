#include "ctx.h"

typedef struct Particle {
    u16 x;
    u16 y;
    u16 z;
    u16 pad[5];
} Particle;

typedef struct Emitter {
    u8 pad0[0x8F];
    u8 index;
} Emitter;

extern u16 D_800AE9D0;
extern Particle D_80145D30;
extern Particle D_80145D48[];

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

void func_8014183C(Emitter *arg0) {
    Particle *p;
    s32 angle;
    u16 seed;

    seed = (D_800AE9D0 * 5) + 1;
    angle = (s32) ((seed >> 8) << 12) / 255;
    p = &D_80145D48[arg0->index];
    D_800AE9D0 = seed;
    p->x = D_80145D30.x + ((func_8002FC40(angle) * 100) >> 12);
    D_800AE9D0 = (D_800AE9D0 * 5) + 1;
    p->y = D_80145D30.y - (D_800AE9D0 >> 8);
    p->z = D_80145D30.z + ((func_8002FB70(angle) * 100) >> 12);
}
