#include "ctx.h"
#include "amuseb1boss.h"

typedef struct {
    s32 vx;                             // x scale (VECTOR for ScaleMatrix, func_80030E80)
    s32 vy;                             // y scale (VECTOR for ScaleMatrix, func_80030E80)
    s32 vz;                             // z scale (VECTOR for ScaleMatrix, func_80030E80)
    s32 unkC;
} Struct16;

extern Struct16 D_80141384_flungPartScale;
extern B1BossFlung D_801421C0_flungPart;

extern s16 func_8002FC40(s32);
extern s16 func_8002FB70(s32);
extern void SpecterLand_DrawModel_8013D63C(B1BossFlung *, Struct16 *, s32);
extern void func_800A3820(void *, s32, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);

void SpecterLand_BossFlungPartUpdate_8013ECD4(void) {
    Struct16 scale;
    SVECTOR fxPos;
    SVECTOR pos;
    s32 angle;
    u16 frame;

    scale = D_80141384_flungPartScale;
    if (D_801421C0_flungPart.timer != 0) {
        frame = D_801421C0_flungPart.animFrame + 1;
        D_801421C0_flungPart.animFrame = frame;
        if (D_801421C0_flungPart.anims->end < frame) {
            D_801421C0_flungPart.animFrame = D_801421C0_flungPart.anims->start;
        }
        angle = (D_801421C0_flungPart.timer << 9) % 4096;
        D_801421C0_flungPart.dir.vx = func_8002FC40(angle);
        D_801421C0_flungPart.dir.vy = 0;
        D_801421C0_flungPart.dir.vz = func_8002FB70(angle);
        SpecterLand_DrawModel_8013D63C(&D_801421C0_flungPart, &scale, 0);
        func_800A3820(&pos, 0, 8);
        pos.vx = D_801421C0_flungPart.pos.vx;
        pos.vy = D_801421C0_flungPart.pos.vy - 0x40;
        pos.vz = D_801421C0_flungPart.pos.vz;
        fxPos = pos;
        Effect_Spawn_80069918(5, &fxPos);
        Effect_Spawn_80069918(5, &fxPos);
        Effect_Spawn_80069918(0x28, &fxPos);
        Effect_Spawn_80069918(0x30, &fxPos);
        D_801421C0_flungPart.pos.vy += D_801421C0_flungPart.velY;
        D_801421C0_flungPart.velY += 2;
        D_801421C0_flungPart.timer--;
    }
}
