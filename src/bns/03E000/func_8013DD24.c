#include "ctx.h"

typedef struct Particle {
    s16 x;
    s16 y;
    s16 flags;
    u8  unk6;
    u8  active;
    s32 vel;
    u8  pad[6];
    s8  index;
} Particle;

typedef struct Thing {
    u8 pad[0xE4];
} Thing;

extern Thing D_800E6A20_zako[];
extern s32 D_800EC2C8;

extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void func_8005815C(Thing *, s32, s32, s32, s32, s32, s32);

void func_8013DD24(Particle *p) {
    Thing *t;
    s16 temp;
    s32 d;

    t = &D_800E6A20_zako[p->index];
    if (Player_WithinXZ_80057114(p->x, p->flags, 0xC8) != 0) {
        temp = p->y;
        d = (temp - D_800EC2C8) + 0x7D;
        if (d < 0) {
            d = -d;
        }
        if (d < 0xC9) {
            func_8005815C(t, 0x64, p->x, temp, p->flags, 0x201, 0x202);
        }
    }
}
