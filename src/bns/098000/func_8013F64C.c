#include "ctx.h"

typedef struct {
    unsigned char pad0[0x50];
    unsigned int field50;
    unsigned char pad54[0x30];
    unsigned char field84;
    unsigned char pad85[0x15];
    short field9A;
    unsigned char pad9C[2];
    short field9E;
    unsigned char padA0[6];
    short fieldA6;
    unsigned char padA8[6];
    short fieldAE;
} Actor;

extern int D_80140D40;
extern int Player_WithinXZ_80057114(int, int, int);
extern int func_800721D0(int);
extern void func_800525C0(Actor *, int);
extern void func_8013F5F8(Actor *);
extern void func_80052884(Actor *);
extern void func_8013D180(Actor *, int, int, int);

void func_8013F64C(Actor *actor)
{
    if (D_80140D40 && (actor->field50 >> 28) == 11 &&
        Player_WithinXZ_80057114(actor->field9A, actor->field9E, actor->fieldA6)) {
        func_800525C0(actor, func_800721D0((unsigned short)actor->field50 & 0xFFF));
        func_8013F5F8(actor);
        D_80140D40 = 0;
        actor->fieldAE = 0;
        actor->field84 = 20;
        func_80052884(actor);
        func_8013D180(actor, 0, 0, 0);
    }
}
