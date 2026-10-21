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
    u8 playerMove;                      // player dancer's move (+0x6D4 + 0x248)
    u8 pad91D[0x85DC - 0x91D];
    u8 stepIndex;                       // current step of the pattern
    u8 pad85DD[3];
    u8 moveDone;                        // 1 once the player did the step's foot/jump move
    u8 matchDone[2];                    // per pom-pom, 1 once match reached 7 (all checks passed)
    u8 match[2];
    u8 pad85E5[7];
    Rec *pattern;                       // current dance pattern (array of 8-byte steps)
} Obj;

void Banana_GameCheckStep_80106090(Obj *o) {
    s32 i;
    Ent *e;
    Ent *e2;
    Sub6D4 *s;
    u8 y = o->pattern[o->stepIndex].y;

    if (o->moveDone == 0) {
        switch (o->playerMove) {
        case 1:
            if (y == 1) {
                o->moveDone = 1;
            }
            break;
        case 2:
            if (y == o->playerMove) {
                o->moveDone = 1;
            }
            break;
        case 3:
            if (y == o->playerMove) {
                o->moveDone = 1;
            }
            break;
        }
    }

    for (i = 0; ({ s32 t = i; t < 2; }); i++) {
        if (o->matchDone[i] == 1) {
            continue;
        }

        o->match[i] = 0;
        s = &o->sub;
        e = &s->ent[i];
        e2 = e;

        if (e->v2 == o->pattern[o->stepIndex].s[i].a) {
            o->match[i] = 1;
        }

        if (e->v1 == 1) {
            o->match[i] |= 2;
        }

        switch (e2->v0) {
        case 1:
            break;
        case 2:
            if (o->pattern[o->stepIndex].s[i].b == 2) {
                o->match[i] |= 4;
            }
            break;
        case 3:
            if (o->pattern[o->stepIndex].s[i].b == 3) {
                o->match[i] |= 4;
            }
            break;
        case 4:
            if (o->pattern[o->stepIndex].s[i].b == 1) {
                o->match[i] |= 4;
            }
            break;
        }

        if (o->match[i] == 7) {
            o->matchDone[i] = 1;
        }
    }
}
