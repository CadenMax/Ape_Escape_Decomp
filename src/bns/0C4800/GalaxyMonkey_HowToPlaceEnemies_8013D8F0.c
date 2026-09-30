#include "ctx.h"

typedef struct Entity1 Entity1;

typedef struct Entity {
    u8 pad0[0x5C];
    s16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    u8 pad81[0x88 - 0x81];
    Entity1 *unk88;
    u8 pad8C[0xB0 - 0x8C];
    s16 unkB0;
} Entity;

typedef struct Foo {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    u8 pad2C[0x74 - 0x2C];
} Foo;

extern Foo D_8013FEA0[];

void GalaxyMonkey_HowToPlaceEnemies_8013D8F0(Entity *arg0, s32 arg1) {
    D_8013FEA0[0].unk24 = 0x600;
    D_8013FEA0[0].unk28 = -0x300;
    D_8013FEA0[1].unk24 = 0x780;
    D_8013FEA0[1].unk28 = -0x180;
    D_8013FEA0[2].unk24 = 0x900;
    D_8013FEA0[2].unk28 = 0;
    D_8013FEA0[3].unk24 = 0xA80;
    D_8013FEA0[3].unk28 = 0x180;
    D_8013FEA0[4].unk24 = 0xC00;
    D_8013FEA0[4].unk28 = 0x300;
}
