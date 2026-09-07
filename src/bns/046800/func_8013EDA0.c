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

typedef struct Unk80141758 {
    char pad0[0xC];
    s16 unkC;
    char padE[6];
} Unk80141758;

extern Unk80141758 D_80141758[];
extern u8 D_801417F8[];

extern void func_8013EC38(Entity *, u8 *, s32);
extern void func_800575A8(void (*)(void));
extern void func_8013F044(void);

void func_8013EDA0(Entity *arg0) {
    s32 i;

    func_8013EC38(arg0, D_801417F8, 0x83);
    for (i = 7; i >= 0; i--) {
        D_80141758[i].unkC = 0;
    }
    func_800575A8(func_8013F044);
}
