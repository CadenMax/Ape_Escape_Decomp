#include "ctx.h"

typedef struct Entity {
    char unk00[0x1C];
    u8 unk1C[8];
    u8 unk24[0x56];
    s8 unk7A;
} Entity;

extern void Collision_Set_80071EA4(int, void *, void *);
extern void Target_Add_8007CDE8(void *);

void ZakoAI_Type56_SatelliteAddCollision_8013E2C4(Entity *arg0) {
    if (arg0->unk7A == 0) {
        Collision_Set_80071EA4(4, &arg0->unk24, arg0);
        Target_Add_8007CDE8(&arg0->unk1C);
        arg0->unk7A = 1;
    }
}
