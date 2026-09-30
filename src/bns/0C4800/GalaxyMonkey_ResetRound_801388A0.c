#include "ctx.h"

typedef struct {
    void *unk0[2];
    s32 unk8;
    s32 unkC;
    s32 unk10;
} List;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x5C - 0x30];
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
    s16 unk6E;
    s32 unk70;
} Body;

extern List D_8013FC18_enemyTargets;
extern Body D_8013FDB0_ships[];

extern void GalaxyMonkey_ClearEnemies_8013A2DC(void);
extern void GalaxyMonkey_ClearPlayerShots_801394C0(void);
extern void GalaxyMonkey_ClearEnemyShots_801394E4(void);
extern void Effects_Init_80069560(void);
extern void Effects_ClearPools_8006AA10(void);
extern void GalaxyMonkey_ClearEdgeWarnings_8013C830(void);

void GalaxyMonkey_ResetRound_801388A0(void) {
    s32 i;
    Body *p;
    void *q;

    D_8013FC18_enemyTargets.unk8 = 0;
    D_8013FC18_enemyTargets.unkC = 0;
    D_8013FC18_enemyTargets.unk10 = 0xA40;
    q = &D_8013FC18_enemyTargets.unk8;
    for (i = 1; i >= 0; i--) {
        D_8013FC18_enemyTargets.unk0[i] = q;
    }
    GalaxyMonkey_ClearEnemies_8013A2DC();
    GalaxyMonkey_ClearPlayerShots_801394C0();
    GalaxyMonkey_ClearEnemyShots_801394E4();
    Effects_Init_80069560();
    Effects_ClearPools_8006AA10();
    GalaxyMonkey_ClearEdgeWarnings_8013C830();
    for (i = 0; i < 2; i++) {
        p = D_8013FDB0_ships;
        p->unk24 = 0;
        p->unk28 = 0;
        p->unk2C = 0xA40;
        p->unk5C = 0;
        p->unk5E = 0;
        p->unk60 = 0;
        p->unk62 = -0x1000;
        p->unk64 = 0;
        p->unk68 = 0;
        p->unk6A = 0;
        p->unk6C = 0x1000;
        p++;
    }
}
