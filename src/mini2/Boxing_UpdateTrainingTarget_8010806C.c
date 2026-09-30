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

extern s32 Boxing_Hypot_80111B30(s32, s32);

void Boxing_UpdateTrainingTarget_8010806C(Entity *e) {
    s32 temp;

    e->unk4 = -0x1B;
    e->unk3A -= e->unk34 / 32;
    e->unk3C -= e->unk36 / 32;
    e->unk3E -= e->unk38 / 32;
    e->unk34 += (e->unk3A - e->unk34 / 32) * 6 / 5;
    e->unk36 += (e->unk3C - e->unk36 / 32) * 6 / 5;
    e->unk38 += (e->unk3E - e->unk38 / 32) * 6 / 5;
    e->unk214 = -0x400;
    e->unk230 = 0x80;
    e->unk228 = 0x80;
    e->unk216 = 0;
    e->unk218 = 0;
    e->unk224 = 0x60 - (e->unk34 >> 5);
    e->unk22C = -0x60 - (e->unk34 >> 5);
    temp = e->unk36 >> 5;
    e->unk22E = temp;
    e->unk226 = temp;
    e->unk23C = -e->unk34;
    e->unk23E = -e->unk36;
    e->unk240 = (e->unk38 >> 3) - (Boxing_Hypot_80111B30(e->unk34, e->unk36) >> 4);
    e->unk238 = 0x800;
    e->unk234 = e->unk36 >> 5;
    e->unk236 = e->unk34 >> 5;
}
