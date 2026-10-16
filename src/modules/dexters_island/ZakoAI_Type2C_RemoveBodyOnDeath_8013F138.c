#include "ctx.h"
#include "zako.h"

extern Zako D_800E6A20_zako[];

extern void Collision_Remove_80072078(void *);
extern void Target_Remove_8007CE24(void *);

// type 0x70 tests its parent's life, type 0x2C its own
void ZakoAI_Type2C_RemoveBodyOnDeath_8013F138(Zako *z) {
    Zako *parent;
    u8 type;

    parent = &D_800E6A20_zako[z->parent];
    type = z->type;
    if (((type == 0x70) && (parent->life == 0)) || ((type == 0x2C) && (z->life == 0))) {
        Collision_Remove_80072078((void *)z->hit[0]);
        Target_Remove_8007CE24((void *)z->attach0);
    }
}
