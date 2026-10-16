#include "ctx.h"
#include "galaxymonkey.h"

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

extern GalaxyBody D_8013FEA0_enemyTemplates[5];

// HowTo calls it with no arguments; neither parameter is read.
void GalaxyMonkey_HowToPlaceEnemies_8013D8F0(Entity *arg0, s32 arg1) {
    D_8013FEA0_enemyTemplates[0].posX = 0x600;
    D_8013FEA0_enemyTemplates[0].posY = -0x300;
    D_8013FEA0_enemyTemplates[1].posX = 0x780;
    D_8013FEA0_enemyTemplates[1].posY = -0x180;
    D_8013FEA0_enemyTemplates[2].posX = 0x900;
    D_8013FEA0_enemyTemplates[2].posY = 0;
    D_8013FEA0_enemyTemplates[3].posX = 0xA80;
    D_8013FEA0_enemyTemplates[3].posY = 0x180;
    D_8013FEA0_enemyTemplates[4].posX = 0xC00;
    D_8013FEA0_enemyTemplates[4].posY = 0x300;
}
