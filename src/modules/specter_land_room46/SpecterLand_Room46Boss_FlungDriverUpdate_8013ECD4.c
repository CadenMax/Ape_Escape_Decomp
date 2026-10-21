#include "ctx.h"
#include "room46boss.h"

typedef struct {
    s32 vx;                             // x scale (VECTOR for ScaleMatrix in SpecterLand_DrawModel)
    s32 vy;                             // y scale (VECTOR for ScaleMatrix in SpecterLand_DrawModel)
    s32 vz;                             // z scale (VECTOR for ScaleMatrix in SpecterLand_DrawModel)
    s32 unkC;
} Struct16;

extern Struct16 D_80141384_flungDriverScale;
extern Room46BossFlungDriver D_801421C0_flungDriver;

extern s16 rcos(s32);
extern s16 rsin(s32);
extern void SpecterLand_DrawModel_8013D63C(Room46BossFlungDriver *, Struct16 *, s32);
extern void memset(void *, s32, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);

void SpecterLand_Room46Boss_FlungDriverUpdate_8013ECD4(void) {
    Struct16 scale;
    SVECTOR fxPos;
    SVECTOR pos;
    s32 angle;
    u16 frame;

    scale = D_80141384_flungDriverScale;

    if (D_801421C0_flungDriver.timer != 0) {
        frame = D_801421C0_flungDriver.animFrame + 1;
        D_801421C0_flungDriver.animFrame = frame;

        if (D_801421C0_flungDriver.anims->end < frame) {
            D_801421C0_flungDriver.animFrame = D_801421C0_flungDriver.anims->start;
        }

        angle = (D_801421C0_flungDriver.timer << 9) % 4096;
        D_801421C0_flungDriver.dir.vx = rcos(angle);
        D_801421C0_flungDriver.dir.vy = 0;
        D_801421C0_flungDriver.dir.vz = rsin(angle);
        SpecterLand_DrawModel_8013D63C(&D_801421C0_flungDriver, &scale, 0);
        memset(&pos, 0, 8);
        pos.vx = D_801421C0_flungDriver.pos.vx;
        pos.vy = D_801421C0_flungDriver.pos.vy - 0x40;
        pos.vz = D_801421C0_flungDriver.pos.vz;
        fxPos = pos;
        Effect_Spawn_80069918(5, &fxPos);
        Effect_Spawn_80069918(5, &fxPos);
        Effect_Spawn_80069918(0x28, &fxPos);
        Effect_Spawn_80069918(0x30, &fxPos);
        D_801421C0_flungDriver.pos.vy += D_801421C0_flungDriver.velY;
        D_801421C0_flungDriver.velY += 2;
        D_801421C0_flungDriver.timer--;
    }
}
