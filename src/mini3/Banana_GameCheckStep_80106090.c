#include "ctx.h"

typedef struct {
    u8 a;
    u8 b;
    u8 c;
} Sub3;

typedef struct {
    u8 x;
    u8 y;
    Sub3 s[2];
} Rec;

typedef struct {
    u8 v0;
    u8 v1;
    u8 v2;
    u8 pad[8];
} Ent;

typedef struct {
    u8 pad0[0x22C];
    Ent ent[2];
} Sub6D4;

typedef struct {
    u8 pad0[0x6D4];
    Sub6D4 sub;
    u8 pad916[0x91C - 0x916];
    u8 unk91C;
    u8 pad91D[0x85DC - 0x91D];
    u8 unk85DC;
    u8 pad85DD[3];
    u8 unk85E0;
    u8 unk85E1[2];
    u8 unk85E3[2];
    u8 pad85E5[7];
    Rec *unk85EC;
} Obj;

void Banana_GameCheckStep_80106090(Obj *o) {
    s32 i;
    Ent *e;
    Ent *e2;
    Sub6D4 *s;
    u8 y = o->unk85EC[o->unk85DC].y;
    if (o->unk85E0 == 0) {
        switch (o->unk91C) {
        case 1:
            if (y == 1) {
                o->unk85E0 = 1;
            }
            break;
        case 2:
            if (y == o->unk91C) {
                o->unk85E0 = 1;
            }
            break;
        case 3:
            if (y == o->unk91C) {
                o->unk85E0 = 1;
            }
            break;
        }
    }
    for (i = 0; ({ s32 t = i; t < 2; }); i++) {
        if (o->unk85E1[i] == 1) {
            continue;
        }
        o->unk85E3[i] = 0;
        s = &o->sub;
        e = &s->ent[i];
        e2 = e;
        if (e->v2 == o->unk85EC[o->unk85DC].s[i].a) {
            o->unk85E3[i] = 1;
        }
        if (e->v1 == 1) {
            o->unk85E3[i] |= 2;
        }
        switch (e2->v0) {
        case 1:
            break;
        case 2:
            if (o->unk85EC[o->unk85DC].s[i].b == 2) {
                o->unk85E3[i] |= 4;
            }
            break;
        case 3:
            if (o->unk85EC[o->unk85DC].s[i].b == 3) {
                o->unk85E3[i] |= 4;
            }
            break;
        case 4:
            if (o->unk85EC[o->unk85DC].s[i].b == 1) {
                o->unk85E3[i] |= 4;
            }
            break;
        }
        if (o->unk85E3[i] == 7) {
            o->unk85E1[i] = 1;
        }
    }
}
