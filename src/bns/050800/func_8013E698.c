#include "ctx.h"

typedef struct {
    unsigned char pad0[0x44];
    unsigned short field44, field46, field48;
    short flags4A;
    unsigned char pad4C[0x10];
    unsigned short frame;
    unsigned char pad5E[0x1F];
    unsigned char field7D, field7E, state;
    unsigned char pad80[8];
    unsigned short *animation;
    unsigned char pad8C[0xE];
    short x, y, z, fieldA0;
    unsigned char padA2[0xE];
    short fieldB0;
    unsigned char padB2[0x16];
    unsigned char fieldC8;
    unsigned char padC9[4];
    unsigned char fieldCD;
    unsigned char padCE[0xE];
    unsigned char fieldDC;
    unsigned char padDD[3];
    unsigned int flags;
} Actor;

extern void Obj_Countdown_800558AC(Actor *, int);
extern void func_8013E0E0(Actor *);
extern void func_80051E54(Actor *);

void func_8013E698(Actor *actor)
{
    short x = actor->x;
    actor->fieldCD = 5;
    actor->field44 = 200;
    actor->fieldB0 = 91;
    actor->flags4A = 0x8103;
    actor->field7D = 8;
    actor->fieldC8 = 14;
    actor->state = 1;
    actor->fieldDC = 5;
    actor->fieldA0 = 0;
    actor->field48 = 0;
    actor->flags &= ~0x1000;
    actor->frame = actor->animation[2];
    Obj_Countdown_800558AC(actor, (short)(x % 60) + 60);
    func_8013E0E0(actor);
    func_80051E54(actor);
}
