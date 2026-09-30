#include "ctx.h"
#include "zako.h"

extern Zako D_800E6A20_zako[];

extern void Collision_Remove_80072078(void *);
extern void Target_Remove_8007CE24(void *);

void ZakoAI_Type2C_RemoveBodyOnDeath_8013F138(Zako *arg0) {
    Zako *other;
    u8 temp;

    other = &D_800E6A20_zako[arg0->parent];
    temp = arg0->type;
    if (((temp == 0x70) && (other->life == 0)) || ((temp == 0x2C) && (arg0->life == 0))) {
        Collision_Remove_80072078((void *)arg0->hit[0]);
        Target_Remove_8007CE24((void *)arg0->attach0);
    }
}
