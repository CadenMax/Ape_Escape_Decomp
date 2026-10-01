#include "ctx.h"

typedef struct {
    s16 a;
    s16 b;
} Pair;

typedef struct {
    u8 pad0[0x22D];
    u8 unk22D;
    u8 pad22E[2];
    u8 unk230;
    u8 unk231;
    u8 pad232[6];
} Ent;

typedef struct {
    u8 pad0[0x1F8];
    Pair unk1F8[6];
    u8 pad210[0x249 - 0x210];
    u8 unk249;
} Obj;

extern u8 D_80118CC8_bobFrame;
extern u8 D_80115E0C_bobTable[];

void Banana_DancerBounce_80103E5C(Obj *o) {
    s32 i, j;
    switch (o->unk249) {
    case 0:
    case 1:
        if (D_80118CC8_bobFrame == 0) {
            o->unk249 = 2;
        }
        break;
    case 2:
        if (D_80118CC8_bobFrame == 0) {
            for (i = 0; i < 2; i++) {
                ((Ent *)((u8 *)o + i * 0xB))->unk22D = 1;
                ((Ent *)((u8 *)o + i * 0xB))->unk231 = 0;
                ((Ent *)((u8 *)o + i * 0xB))->unk230 = 2;
            }
        }
        for (j = 2; j < 4; j++) {
            { s8 *t = (s8 *)D_80115E0C_bobTable; o->unk1F8[j].b = t[D_80118CC8_bobFrame]; }
        }
        for (i = 4; i < 6; i++) {
            { s8 *t = (s8 *)D_80115E0C_bobTable; o->unk1F8[i].b += t[D_80118CC8_bobFrame]; }
        }
        break;
    }
}
