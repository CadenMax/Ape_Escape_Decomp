#include "ctx.h"
#include "zako.h"

typedef struct Particle {
    s16 x;
    s16 y;
    s16 z;                              // 0x04 ZakoType1AShot.z
    u8  unk6;
    u8  active;
    s32 vel;
    u8  pad[6];
    s8  index;
} Particle;

extern Zako D_800E6A20_zako[];
extern s32 D_800EC2C8_playerPosY;

extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Zako_AddHitSphere_8005815C(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type20_ShotHitTest_8013DD24(Particle *p) {
    Zako *t;
    s16 temp;
    s32 d;

    t = &D_800E6A20_zako[p->index];

    if (Player_WithinXZ_80057114(p->x, p->z, 0xC8) != 0) {
        temp = p->y;
        d = (temp - D_800EC2C8_playerPosY) + 0x7D;
        if (d < 0) {
            d = -d;
        }

        if (d < 0xC9) {
            Zako_AddHitSphere_8005815C(t, 0x64, p->x, temp, p->z, 0x201, 0x202);
        }
    }
}
