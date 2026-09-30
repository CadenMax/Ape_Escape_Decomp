#include "ctx.h"
#include "zako.h"

typedef struct Particle {
    u16 x;
    u16 y;
    u16 z;
    u16 pad[5];
} Particle;

extern u16 D_800AE9D0_rand1;
extern Particle D_80145D30_type1EArcPoint;
extern Particle D_80145D48_pylonStrikePoints[];

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

void ZakoAI_Type24_PickStrikePoint_8014183C(Zako *arg0) {
    Particle *p;
    s32 angle;
    u16 seed;

    seed = (D_800AE9D0_rand1 * 5) + 1;
    angle = (s32) ((seed >> 8) << 12) / 255;
    p = &D_80145D48_pylonStrikePoints[arg0->unk8F];
    D_800AE9D0_rand1 = seed;
    p->x = D_80145D30_type1EArcPoint.x + ((func_8002FC40(angle) * 100) >> 12);
    D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
    p->y = D_80145D30_type1EArcPoint.y - (D_800AE9D0_rand1 >> 8);
    p->z = D_80145D30_type1EArcPoint.z + ((func_8002FB70(angle) * 100) >> 12);
}
