#include "ctx.h"
#include "zako.h"

typedef struct Deb {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x40];
    s16 velX;                           // added to x each frame
    s16 velY;                           // added to y; +7 per frame, halved and negated on hitting the floor
    s16 velZ;                           // added to z each frame
    s16 spinX;                          // added to rotX each frame (mod 4096)
    s16 spinY;                          // added to rotY each frame
    s16 spinZ;                          // added to rotZ each frame
    s16 rotX;                           // rotation angles (&rotX is the SVECTOR for func_80030FC0)
    s16 rotY;                           // rotY
    s16 rotZ;                           // rotZ
    u8 owner;                           // the bursting zako's slot (Zako.slot); no reader found
    u8 life;                            // frames left: 0x1E at the burst, -1 per frame; 0 = inactive
    s16 scale;                          // uniform ScaleMatrix factor (0x1000 = 1.0): 0x1000/(i%3+4)
    s16 floorY;                         // y the piece bounces on: the bursting zako's posY - 0x32
    u8 pad88[0];
} Deb;

extern Deb D_80141950_type40Debris[16];
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
#define RAND0() (t = D_800AE9D0_rand1 * 5 + 1, D_800AE9D0_rand1 = t, t >> 8)
#define RAND1() (t = D_800AE9D2_rand2 * 5 + 1, D_800AE9D2_rand2 = t, t >> 8)

void ZakoAI_Type40_BurstDebris_8013D89C(Zako *obj) {
    Deb *p;
    s32 i;
    s32 a, b, c, d, e;
    u16 t;
    s32 w;

    for (i = 0; i < 16; i++) {
        p = &D_80141950_type40Debris[i];
        d = RAND1();
        p->x = obj->posX + d - 0x80;
        a = RAND0();
        e = RAND1(); p->y = obj->posY - e;
        b = RAND0();
        c = RAND0();
        p->z = obj->posZ + RAND1() - 0x80;
        p->rotZ = 0;
        p->rotY = 0;
        p->rotX = 0;
        p->velX = (a - 0x80) / 3;
        w = 0x1000 / (i % 3 + 4);
        p->velZ = (b - 0x80) / 3;
        p->velY = -c / 3 - 0x20;
        p->spinX = ((u16)(RAND0() % 4U) << 12) / 360;
        p->spinY = ((u16)(RAND0() % 4U) << 12) / 360;
        p->spinZ = ((u16)(RAND0() % 4U) << 12) / 360;
        p->life = 0x1E;
        p->owner = obj->slot;
        p->floorY = obj->posY - 0x32;
        p->scale = w;
    }
}
