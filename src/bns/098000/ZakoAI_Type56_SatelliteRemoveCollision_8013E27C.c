#include "ctx.h"

typedef struct Struct8013E27C {
    u8 pad0[0x1C];
    u8 unk1C[8];
    u8 unk24[0x2C];
    s32 unk50;
    u8 pad54[0x1F];
    s8 unk73;
    s8 pad74[6];
    s8 unk7A;
} Struct8013E27C;

extern void Collision_Remove_80072078(void *);
extern void Target_Remove_8007CE24(void *);

void ZakoAI_Type56_SatelliteRemoveCollision_8013E27C(Struct8013E27C *sat) {
    sat->unk73 = 0;
    if (sat->unk7A != 0) {
        Collision_Remove_80072078(sat->unk24);
        Target_Remove_8007CE24(sat->unk1C);
        sat->unk7A = 0;
        sat->unk50 = 0;
    }
}
