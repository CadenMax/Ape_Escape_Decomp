#include "ctx.h"
#include "galaxymonkey.h"
#include "game.h"

typedef struct {
    u8 pad0[0x20];
} Obj20;

typedef struct {
    u16 a;
    u16 b;
} Pair;

extern GalaxyBody D_8013FDB0_ships[2];
extern GalaxyBody D_8013FEA0_enemyTemplates[5];
extern Obj20 D_80140240_stickModels[];
extern Pair D_8013F188_enemyHitsAndRadius[];
extern s32 *D_8013FDA0_highScores;
extern u8 D_8013EE24_strDataInit[];
extern Game D_800EC410_game;
extern GalaxyPlayers D_8013FC38_players;
extern GalaxyPlayState D_8013F420_playState;

extern void Model_Bind_80015AE0(GalaxyBody *, u32 *);
extern void GalaxyMonkey_BindStaticModel_801385F8(GalaxyBody *, u32 *);
extern void RoomModel_Bind_80015C54(Obj20 *, u32 *);
extern s32 *Save_MinigameData_800119F4(s32);
extern void func_800A3800(u8 *);
extern void GalaxyMonkey_ResetHighScores_8013609C(void);

void GalaxyMonkey_InitAssets_80138634(void) {
    u32 *base = (u32 *)0x80154000;
    u32 *q;
    s32 i;
    s32 *r;
    s32 t;

    for (i = 0; i < 2; i++) {
        Model_Bind_80015AE0(&D_8013FDB0_ships[i], base + (u16)base[i + 1]);
        D_8013FDB0_ships[i].animFrame = 0;
        D_8013FDB0_ships[i].anim = 0;
    }
    for (i = 0; i < 3; i++) {
        Model_Bind_80015AE0(&D_8013FEA0_enemyTemplates[i], base + (u16)base[i * 2 + 3]);
        q = (u32 *)(((u16)base[i * 2 + 4] << 2) + (u32)base);
        D_8013FEA0_enemyTemplates[i].animData = q + *q + 1;
        D_8013FEA0_enemyTemplates[i].ranges = (GalaxyAnimRange *)(base + (u16)base[i * 2 + 4] + 1);
        D_8013FEA0_enemyTemplates[i].animFrame = 0;
        D_8013FEA0_enemyTemplates[i].anim = 0;
        D_8013FEA0_enemyTemplates[i].hits = D_8013F188_enemyHitsAndRadius[i].a;
        D_8013FEA0_enemyTemplates[i].radius = D_8013F188_enemyHitsAndRadius[i].b;
        D_8013FEA0_enemyTemplates[i].drawKind = 0;
    }
    for (; i < 5; i++) {
        GalaxyMonkey_BindStaticModel_801385F8(&D_8013FEA0_enemyTemplates[i], base + (u16)base[i + 6]);
        D_8013FEA0_enemyTemplates[i].hits = D_8013F188_enemyHitsAndRadius[i].a;
        D_8013FEA0_enemyTemplates[i].radius = D_8013F188_enemyHitsAndRadius[i].b;
        D_8013FEA0_enemyTemplates[i].drawKind = 1;
    }
    for (i = 0; i < 2; i++) {
        RoomModel_Bind_80015C54(&D_80140240_stickModels[i], base + (u16)base[i + 11]);
    }
    r = Save_MinigameData_800119F4(2);
    t = *r;
    D_8013FDA0_highScores = r;
    if (t == 0) {
        func_800A3800(D_8013EE24_strDataInit);
        *D_8013FDA0_highScores = 1;
        GalaxyMonkey_ResetHighScores_8013609C();
    }
    if (D_800EC410_game.vibration) {
        D_8013FC38_players.pl[0].vibration = 1;
        D_8013FC38_players.pl[1].vibration = 1;
    }
    D_8013F420_playState.hiNormal = D_8013FDA0_highScores[1];
    D_8013F420_playState.hiTimeAttack = D_8013FDA0_highScores[2];
}
