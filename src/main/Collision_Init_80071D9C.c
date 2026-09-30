#include "ctx.h"
#include "game.h"

typedef struct {
    short field0, field2;
    int field4, field8, fieldC, field10;
} Entry;

typedef struct {
    unsigned char data[0x38];
} Effect;

typedef struct {
    short field0, field2;
    int field4;
    short field8, fieldA;
} Slot;

extern int D_800B21B8, D_800B21BC;
extern Entry D_800BBE60[];
extern Effect D_800BD260[];
extern short D_800BEE60[];
extern Slot D_800BEF60[];
extern Game D_800EC410;
extern int Collision_ClearShape_800722EC(Effect *);

int Collision_Init_80071D9C(void)
{
    int i = 0;
    D_800B21B8 = 0;
    D_800B21BC = 0;
    for (; i < 256; i++) {
        D_800BBE60[i].field0 = -1;
        D_800BBE60[i].field2 = -1;
        D_800BBE60[i].field4 = 0;
        D_800BBE60[i].field8 = 0;
        D_800BBE60[i].fieldC = 0;
        D_800BBE60[i].field10 = 0;
    }
    for (i = 0; i < 128; i++) {
        D_800BEE60[i] = -1;
        Collision_ClearShape_800722EC(&D_800BD260[i]);
    }
    for (i = 0; i < 16; i++) {
        D_800BEF60[i].field0 = -1;
        D_800BEF60[i].field2 = 0;
        D_800BEF60[i].field8 = 0;
        D_800BEF60[i].field4 = 0;
    }
    D_800EC410.skipAreaFloor = D_800EC410.queryMode = 0;
    D_800EC410.floorIgnoreObj = -1;
    return 0;
}
