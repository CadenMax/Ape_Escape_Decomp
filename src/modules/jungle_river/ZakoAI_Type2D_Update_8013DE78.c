#include "ctx.h"
#include "zako.h"

typedef struct Rect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern void ZakoAI_Type2D_ApproachY_8013DE24(Zako *, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);

// ZAKO type 0x2D (D_800AF430_zakoHandlers[0x2D]): circles its home and eases to home height.
void ZakoAI_Type2D_Update_8013DE78(Zako *actor) {
    if (((actor->flags.w >> 3) & 1) == 0) {
        actor->shadowSize = 0x32;
        actor->turnSpeed = 0x5B;
        actor->attack = 2;
        actor->collFlags = 0x103;
        actor->turnSpeed = 0x16;
        actor->radius = 0xDC;
        actor->height = 0xA0;
        Zako_InitOrbit_80055F3C(actor, 0x13);
        actor->anim = 0;
        actor->animFrame = *actor->animTable;
        actor->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(actor, actor->radius);

    if (actor->state == 1) {
        Zako_OrbitHome_80055E8C(actor, 0x13);
        ZakoAI_Type2D_ApproachY_8013DE24(actor, actor->homeY, 0x1C);
        Obj_ApplyVelocity_80055510(actor);
    }
}
