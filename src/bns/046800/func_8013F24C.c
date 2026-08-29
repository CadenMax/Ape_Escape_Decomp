#include "ctx.h"

typedef struct Unk88 {
    u16 unk0;
    u16 unk2;
} Unk88;

typedef struct Entity {
    char pad00[0x50];
    u32 unk50;
    char pad54[0x8];
    s16 unk5C;
    char pad5E[0x21];
    u8 unk7F;
    char pad80[0x8];
    Unk88 *unk88;
    char pad8C[0x41];
    u8 unkCD;
    u8 unkCE;
    char padCF[0x11];
    u32 unkE0;
} Entity;

extern void func_800573C0(Entity *, int, int, int);
extern void func_80052600(Entity *);
extern void func_80052884(Entity *);

void func_8013F24C(Entity *e) {
    if ((e->unk50 >> 28) == 0xB && ((e->unkE0 >> 1) & 1) == 0) {
        e->unkCE = e->unk7F;
        e->unk7F = e->unkCD;
        e->unk5C = e->unk88[e->unk7F].unk0;
        func_800573C0(e, 0, 0, 0);
        func_80052600(e);
        func_80052884(e);
    }
}
