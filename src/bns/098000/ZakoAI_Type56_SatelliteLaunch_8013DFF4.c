#include "ctx.h"

typedef struct Entity {
    u8 unk00[0x72];
    u8 unk72;
    u8 unk73[0xA];
    u8 unk7D;
} Entity;

extern void ZakoAI_Type56_SatelliteSetAnim_8013D8F0(Entity *, s32);
extern void ZakoAI_Type56_SatelliteStartLoopSE_8013DA44(Entity *);

void ZakoAI_Type56_SatelliteLaunch_8013DFF4(Entity *arg0) {
    arg0->unk72 = 2;
    arg0->unk7D = 0x46;
    ZakoAI_Type56_SatelliteSetAnim_8013D8F0(arg0, 1);
    ZakoAI_Type56_SatelliteStartLoopSE_8013DA44(arg0);
}
