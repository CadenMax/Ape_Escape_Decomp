#include "ctx.h"
#include "amuseb1boss.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Struct16;

extern Struct16 D_80141384;
extern B1BossWreck D_801421C0_wreck;

extern s16 func_8002FC40(s32);
extern s16 func_8002FB70(s32);
extern void SpecterLand_DrawModel_8013D63C(B1BossWreck *, Struct16 *, s32);
extern void func_800A3820(void *, s32, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);

void SpecterLand_BossWreckUpdate_8013ECD4(void) {
    Struct16 sp10;
    SVECTOR fxPos;
    SVECTOR pos;
    s32 angle;
    u16 frame;

    sp10 = D_80141384;
    if (D_801421C0_wreck.timer != 0) {
        frame = D_801421C0_wreck.animFrame + 1;
        D_801421C0_wreck.animFrame = frame;
        if (D_801421C0_wreck.anims->end < frame) {
            D_801421C0_wreck.animFrame = D_801421C0_wreck.anims->start;
        }
        angle = (D_801421C0_wreck.timer << 9) % 4096;
        D_801421C0_wreck.dir.vx = func_8002FC40(angle);
        D_801421C0_wreck.dir.vy = 0;
        D_801421C0_wreck.dir.vz = func_8002FB70(angle);
        SpecterLand_DrawModel_8013D63C(&D_801421C0_wreck, &sp10, 0);
        func_800A3820(&pos, 0, 8);
        pos.vx = D_801421C0_wreck.pos.vx;
        pos.vy = D_801421C0_wreck.pos.vy - 0x40;
        pos.vz = D_801421C0_wreck.pos.vz;
        fxPos = pos;
        Effect_Spawn_80069918(5, &fxPos);
        Effect_Spawn_80069918(5, &fxPos);
        Effect_Spawn_80069918(0x28, &fxPos);
        Effect_Spawn_80069918(0x30, &fxPos);
        D_801421C0_wreck.pos.vy += D_801421C0_wreck.velY;
        D_801421C0_wreck.velY += 2;
        D_801421C0_wreck.timer--;
    }
}
