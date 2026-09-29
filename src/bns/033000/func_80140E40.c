#include "ctx.h"

typedef struct Entity {
    u8 pad0[0x32];
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Entity;

typedef struct Actor {
    s32 unk0;
    s16 unk4;
    s16 unk6;
} Actor;

typedef struct Big {
    u8 pad0[0x8214];
    Entity *entities;
} Big;

extern Big D_800EC410;
extern void Sound_PlaySEAt_80087AF8(s32, Entity *);

s32 func_80140E40(Actor *arg0) {
    Entity *e;
    s16 id;

    e = &D_800EC410.entities[arg0->unk4];
    id = e->unk32;
    if ((id == 1) || (id == 0x3D) || (id == 0xA1) || (id == 0xDD)) {
        Sound_PlaySEAt_80087AF8(0x9C, e);
    }
    return 0;
}
