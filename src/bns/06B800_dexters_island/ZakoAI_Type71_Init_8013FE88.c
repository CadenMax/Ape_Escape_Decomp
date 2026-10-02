#include "ctx.h"
#include "zako.h"

typedef struct SubB4 {
    char pad0[0x20];
    s16 radius;                         // 0x20 CollisionShape.radius
    s16 height;                         // 0x22 CollisionShape.height
} SubB4;

extern s32 D_80143898_childrenCleared;
extern s32 D_8014389C_childrenAway;
extern s32 D_801438A0_nextBodyBox;
extern s32 D_801438A8_type71Target;

extern void DextersIsland_AddBodyBox_8013EF98(Zako *, s32);
extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Target_Add_8007CDE8(s32 *);
extern void Zako_SpawnType_80056BE4(s32, s32, s32);

void ZakoAI_Type71_Init_8013FE88(Zako *z) {
    s32 i;

    z->turnSpeed = 0x5B;
    z->size = 0xC;
    z->viewRadius = -0x960;
    z->life = 0x18;
    D_80143898_childrenCleared = 1;
    D_8014389C_childrenAway = 4;
    z->shadowSize = 0;
    D_801438A0_nextBodyBox = 1;
    z->homeY -= 0x1F4;
    z->posY = (s16) z->homeY;
    DextersIsland_AddBodyBox_8013EF98(z, 0);
    ((SubB4 *)z->hit[0])->radius = 0x10E;
    ((SubB4 *)z->hit[0])->height = 0x1D6;
    z->flags.w |= 0x2000;
    z->attach0 = Zako_AllocAttachPoint_80057160(z, 9, -1);
    Target_Add_8007CDE8(&D_801438A8_type71Target);
    for (i = 0; i < 4; i++) {
        Zako_SpawnType_80056BE4(0x70, 0, z->slot);
    }
    Zako_SpawnType_80056BE4(0x30, 0, z->slot);
    z->state = 1;
    z->anim = 0;
    z->animFrame = *z->animTable;
}
