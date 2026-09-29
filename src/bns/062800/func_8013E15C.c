#include "ctx.h"

typedef struct Entity {
    char pad0[4];
    s16 unk4;
    char pad6[0x34 - 6];
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    s16 unk3E;
    char pad40[0x214 - 0x40];
    s16 unk214;
    s16 unk216;
    s16 unk218;
    char pad21A[0x224 - 0x21A];
    s16 unk224;
    s16 unk226;
    s16 unk228;
    char pad22A[2];
    s16 unk22C;
    s16 unk22E;
    s16 unk230;
    char pad232[2];
    s16 unk234;
    s16 unk236;
    s16 unk238;
    char pad23A[2];
    s16 unk23C;
    s16 unk23E;
    s16 unk240;
} Entity;

extern void Obj_PlaySE_80055424(Entity *, int);

void func_8013E15C(Entity *entity) {
    Obj_PlaySE_80055424(entity, 0x60);
}
