#include "ctx.h"
#include "zako.h"

typedef struct Deb {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x40];
    s16 velX;                           // 0x70 velocity; UpdateDebris adds 7 to velY per frame
    s16 velY;                           // 0x72
    s16 velZ;                           // 0x74
    s16 spinX;                          // 0x76 added to rotX..Z per frame (mod 0x1000)
    s16 spinY;                          // 0x78
    s16 spinZ;                          // 0x7A
    s16 rotX;                           // 0x7C rotation angles (func_80030FC0)
    s16 rotY;                           // 0x7E
    s16 rotZ;                           // 0x80
    u8 owner;                           // 0x82 slot of the zako that burst
    u8 life;                            // 0x83 frames left; 0 = not drawn
    s16 floorY;                         // 0x84 y the piece bounces on: the zako's posY - 0x32
    s16 scale;                          // 0x86 model scale ((i % 3 + 2) << 12)
} Deb;

extern Deb D_80142CE0_type57Debris[20];
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;

#define RAND0() (t = D_800AE9D0_rand1 * 5 + 1, D_800AE9D0_rand1 = t, t >> 8)
#define RAND1() (t = D_800AE9D2_rand2 * 5 + 1, D_800AE9D2_rand2 = t, t >> 8)
void ZakoAI_Type57_ScatterDebris_8013DB44(Zako *obj) {
    Deb *p;
    s32 i;
    s32 a;
    u16 t;

    for (i = 0; i < 20; i++) {
        p = &D_80142CE0_type57Debris[i];
        p->x = obj->posX + RAND1() - 0x80;
        p->y = obj->posY - RAND1();
        p->z = obj->posZ + RAND1() - 0x80;
        a = RAND0() - 0x80;
        p->velX = a / 4 + ((obj->dir.vx * 5) >> 11);
        p->velZ = (RAND0() - 0x80) / 4 + ((obj->dir.vz * 5) >> 11);
        p->velY = -RAND0() / 4 - 0x20;
        p->spinX = ((u16)(RAND0() % 20U) << 12) / 360;
        p->spinY = ((u16)(RAND0() % 20U) << 12) / 360;
        p->spinZ = ((u16)(RAND0() % 20U) << 12) / 360;
        p->rotZ = 0;
        p->rotY = 0;
        p->rotX = 0;
        p->life = 0x1E;
        p->owner = obj->slot;
        p->floorY = obj->posY - 0x32;
        p->scale = (i % 3 + 2) << 12;
    }
}
