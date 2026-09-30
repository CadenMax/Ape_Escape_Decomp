#include "ctx.h"
#include "zako.h"

typedef struct SubB4 {
    char pad0[0x20];
    s16 unk20;
    s16 unk22;
} SubB4;

extern s32 D_80143898_childrenCleared;
extern s32 D_8014389C_childrenAway;
extern s32 D_801438A0_nextBodyBox;
extern s32 D_801438A8_type71Target;

extern void DextersIsland_AddBodyBox_8013EF98(Zako *, s32);
extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Target_Add_8007CDE8(s32 *);
extern void Zako_SpawnType_80056BE4(s32, s32, s32);

void ZakoAI_Type71_Init_8013FE88(Zako *arg0) {
    s32 i;

    arg0->turnSpeed = 0x5B;
    arg0->size = 0xC;
    arg0->viewRadius = -0x960;
    arg0->life = 0x18;
    D_80143898_childrenCleared = 1;
    D_8014389C_childrenAway = 4;
    arg0->shadowSize = 0;
    D_801438A0_nextBodyBox = 1;
    arg0->homeY -= 0x1F4;
    arg0->posY = (s16) arg0->homeY;
    DextersIsland_AddBodyBox_8013EF98(arg0, 0);
    ((SubB4 *)arg0->hit[0])->unk20 = 0x10E;
    ((SubB4 *)arg0->hit[0])->unk22 = 0x1D6;
    arg0->flags.w |= 0x2000;
    arg0->attach0 = Zako_AllocAttachPoint_80057160(arg0, 9, -1);
    Target_Add_8007CDE8(&D_801438A8_type71Target);
    for (i = 0; i < 4; i++) {
        Zako_SpawnType_80056BE4(0x70, 0, arg0->slot);
    }
    Zako_SpawnType_80056BE4(0x30, 0, arg0->slot);
    arg0->state = 1;
    arg0->anim = 0;
    arg0->animFrame = *arg0->animTable;
}
