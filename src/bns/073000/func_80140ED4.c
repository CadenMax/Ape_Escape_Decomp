#include "ctx.h"

typedef struct Actor {
    /* 0x00 */ s8 pad0[0xE];
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s8 pad10[8];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ s8 pad1A[0x18];
    /* 0x32 */ s16 unk32;
    /* 0x34 */ s8 pad34[4];
} Actor;

typedef struct Msg {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
} Msg;

typedef struct Node {
    /* 0x00 */ s8 pad0[0x16];
    /* 0x16 */ u16 unk16;
    /* 0x18 */ s8 pad18[8];
} Node;

typedef struct Anim {
    /* 0x00 */ s8 pad0[0xC];
} Anim;

typedef struct Heap {
    /* 0x0000 */ s8 pad0[0x8214];
    /* 0x8214 */ Actor *actors;
    /* 0x8218 */ s8 pad8218[4];
} Heap;

extern Heap D_800EC410;
extern Node *D_800B4E24;
extern Anim D_801414C8[];

extern void func_80070310(Actor *, Anim *);
extern void Sound_PlaySEAt_80087AF8(s32, Actor *);

s32 func_80140ED4(Msg *arg0) {
    Msg *msg;
    Actor *actor;
    s16 temp;
    u16 count;

    msg = arg0;
    actor = &D_800EC410.actors[msg->unk4];
    switch (msg->unk2) {
    case 0:
        count = msg->unk6 + 1;
        msg->unk6 = count;
        if (msg->unk8 < (s16)count) {
            msg->unk2 = 1;
            temp = actor->unkE;
            if (temp >= 0) {
                D_800B4E24[temp].unk16 = 0xFFFF;
            }
            actor->unk18 = (actor->unk18 & 0xFFF0) | 2;
        }
        break;
    case 1:
        if (actor->unk32 == ((msg->unkC * 2) + 1)) {
            func_80070310(actor, &D_801414C8[msg->unkA]);
            Sound_PlaySEAt_80087AF8(0x4D, actor);
            Sound_PlaySEAt_80087AF8(0x5F, actor);
        }
        break;
    }
    return 0;
}
