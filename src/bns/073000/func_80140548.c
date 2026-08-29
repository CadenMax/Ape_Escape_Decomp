#include "ctx.h"

typedef struct Unk88 {
    u16 unk0;
    u16 unk2;
} Unk88;

typedef struct Entity {
    u8 pad0[0x50];
    u32 unk50;
    u8 pad54[0x8];
    s16 unk5C;
    u8 pad5E[0x21];
    u8 unk7F;
    u8 pad80[0x8];
    Unk88 *unk88;
    u8 pad8C[0x41];
    u8 unkCD;
    u8 unkCE;
    u8 padCF[0x11];
    u32 unkE0;
} Entity;

extern void func_80052600(Entity *);
extern void func_80052884(Entity *);

s32 func_80140548(Entity *e) {
    if ((e->unk50 >> 28) == 0xB) {
        e->unkE0 &= 0xFF3FFFFF;
        e->unkCE = e->unk7F;
        e->unk7F = e->unkCD;
        e->unk5C = e->unk88[e->unk7F].unk0;
        func_80052600(e);
        func_80052884(e);
        return 1;
    }
    return 0;
}
