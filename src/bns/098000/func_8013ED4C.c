#include "ctx.h"

typedef struct {
    unsigned char pad0[0x44];
    short field44, field46, field48, flags4A;
    unsigned char pad4C[0x31];
    unsigned char field7D;
    unsigned char pad7E[3];
    unsigned char field81;
    unsigned char pad82[0xA];
    unsigned short field8C;
    unsigned char pad8E[0x12];
    short fieldA0;
    unsigned char padA2[0xE];
    short fieldB0;
    unsigned char padB2[0x16];
    unsigned char fieldC8;
    unsigned char padC9[4];
    unsigned char fieldCD;
    unsigned char padCE[0x12];
    unsigned int flags;
} Actor;

typedef struct {
    unsigned char pad0[0x20];
    short field20, field22, field24, flags26;
} Effect;

extern int D_80140D40, D_80140D44, D_80140D48;
extern Effect D_80140D00;
extern SVECTOR D_80140D38;
extern void func_8013EC24(Actor *);
extern void Collision_Set_80071EA4(int, Effect *, Actor *);
extern void func_8007CDE8(SVECTOR *);
extern void func_8005868C(Actor *, int);

void func_8013ED4C(Actor *actor)
{
    actor->fieldA0 = 180;
    actor->field48 = 1;
    actor->flags4A = 0x8103;
    actor->field44 = 220;
    actor->field46 = 40;
    actor->fieldB0 = 56;
    actor->field7D = 10;
    actor->field81 = 24;
    actor->fieldC8 = 15;
    actor->fieldCD = 1;
    D_80140D40 = 1;
    D_80140D44 = 0;
    D_80140D48 = 0;
    actor->flags = (actor->flags & ~0x1000) | 0x200000;
    D_80140D00.field20 = 160;
    D_80140D00.field22 = 360;
    D_80140D00.field24 = 1;
    D_80140D00.flags26 = 0x8103;
    func_8013EC24(actor);
    Collision_Set_80071EA4(4, &D_80140D00, actor);
    func_8007CDE8(&D_80140D38);
    if (actor->field8C != 0) {
        func_8005868C(actor, 1);
    }
}
