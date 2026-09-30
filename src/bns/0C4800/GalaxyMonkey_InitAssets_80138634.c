#include "ctx.h"
#include "game.h"

typedef struct {
    u8 pad0[0x18];
    u32 *unk18;
    u8 pad1C[0x44 - 0x1C];
    s16 unk44;
    s16 pad46;
    s16 unk48;
    s16 pad4A;
    u8 pad4C[4];
    s32 unk50;
    u8 pad54[0x5C - 0x54];
    s16 unk5C;
    s16 unk5E;
    u8 pad60[0x70 - 0x60];
    u32 *unk70;
} Item;

typedef struct {
    u8 pad0[0x20];
} Obj20;

typedef struct {
    u16 a;
    u16 b;
} Pair;

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    u8 padC[0x38 - 0xC];
} Pad;

typedef struct {
    u8 pad0[0x2C];
    s32 unk2C;
    s32 unk30;
} State;

extern Item D_8013FDB0_ships[];
extern Item D_8013FEA0[];
extern Obj20 D_80140240_stickModels[];
extern Pair D_8013F188[];
extern s32 *D_8013FDA0_highScores;
extern u8 D_8013EE24_strDataInit[];
extern Game D_800EC410_game;
extern Pad D_8013FC38_players[];
extern State D_8013F420_playState;

extern void Model_Bind_80015AE0(Item *, u32 *);
extern void GalaxyMonkey_BindStaticModel_801385F8(Item *, u32 *);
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
        D_8013FDB0_ships[i].unk5C = 0;
        D_8013FDB0_ships[i].unk5E = 0;
    }
    for (i = 0; i < 3; i++) {
        Model_Bind_80015AE0(&D_8013FEA0[i], base + (u16)base[i * 2 + 3]);
        q = (u32 *)(((u16)base[i * 2 + 4] << 2) + (u32)base);
        D_8013FEA0[i].unk18 = q + *q + 1;
        D_8013FEA0[i].unk70 = base + (u16)base[i * 2 + 4] + 1;
        D_8013FEA0[i].unk5C = 0;
        D_8013FEA0[i].unk5E = 0;
        D_8013FEA0[i].unk48 = D_8013F188[i].a;
        D_8013FEA0[i].unk44 = D_8013F188[i].b;
        D_8013FEA0[i].unk50 = 0;
    }
    for (; i < 5; i++) {
        GalaxyMonkey_BindStaticModel_801385F8(&D_8013FEA0[i], base + (u16)base[i + 6]);
        D_8013FEA0[i].unk48 = D_8013F188[i].a;
        D_8013FEA0[i].unk44 = D_8013F188[i].b;
        D_8013FEA0[i].unk50 = 1;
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
        D_8013FC38_players[1].unkA = 1;
        D_8013FC38_players[2].unkA = 1;
    }
    D_8013F420_playState.unk2C = D_8013FDA0_highScores[1];
    D_8013F420_playState.unk30 = D_8013FDA0_highScores[2];
}
