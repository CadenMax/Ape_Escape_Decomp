#include "ctx.h"

typedef struct {
    s16 a;
    s16 b;
} Pair;

typedef struct {
    u8 pad0[0x22D];
    u8 state;                           // arm input state (+0x22D = Ent1.state)
    u8 pad22E[2];
    u8 cnt;                             // shake flips (+0x230 = Ent1.cnt)
    u8 timer;                           // frames to next flip (+0x231 = Ent1.timer)
    u8 pad232[6];
} Ent;

typedef struct {
    u8 pad0[0x1F8];
    Pair off[6];                        // per-part offset (x = a, y = b)
    u8 pad210[0x249 - 0x210];
    u8 bounceState;                     // 0/1 wait for bob frame 0, 2 bobbing (Banana_DancerBounce_80103E5C)
} Obj;

extern u8 D_80118CC8_bobFrame;
extern u8 D_80115E0C_bobTable[];

void Banana_DancerBounce_80103E5C(Obj *o) {
    s32 i, j;

    switch (o->bounceState) {
    case 0:
    case 1:
        if (D_80118CC8_bobFrame == 0) {
            o->bounceState = 2;
        }
        break;
    case 2:
        if (D_80118CC8_bobFrame == 0) {
            for (i = 0; i < 2; i++) {
                ((Ent *)((u8 *)o + i * 0xB))->state = 1;
                ((Ent *)((u8 *)o + i * 0xB))->timer = 0;
                ((Ent *)((u8 *)o + i * 0xB))->cnt = 2;
            }
        }

        for (j = 2; j < 4; j++) {
            { s8 *t = (s8 *)D_80115E0C_bobTable; o->off[j].b = t[D_80118CC8_bobFrame]; }
        }

        for (i = 4; i < 6; i++) {
            { s8 *t = (s8 *)D_80115E0C_bobTable; o->off[i].b += t[D_80118CC8_bobFrame]; }
        }
        break;
    }
}
