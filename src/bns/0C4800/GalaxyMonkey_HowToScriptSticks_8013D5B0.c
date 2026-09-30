#include "ctx.h"
#include "game.h"

typedef struct {
    u8 pad[0x28];
    s32 unk28;
    s32 unk2C;
} Body;

typedef struct {
    u8 pad0[0x20];
    s8 unk20;
    s8 unk21;
    s8 unk22;
    s8 unk23;
    u8 pad24[0x2C - 0x24];
    SVECTOR unk2C;
    u8 pad34[2];
    s16 unk36;
} PadState;

extern Game D_800EC410_game;
extern Body D_8013FDB0_ships;
extern PadState D_8013FC38_players;
extern s8 D_8013F417_howToStickX;
extern s8 D_8013F418_howToStickY;
extern s8 D_8013F419_howToAimX;
extern s8 D_8013F41A_howToAimY;

extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void GalaxyMonkey_HowToMovePointer_8013D07C(s32);
extern void GalaxyMonkey_SpawnPowerUp_8013B8F8(s32, VECTOR *, SVECTOR *);
extern s8 Math_StepToward_800463C4(s32, s32, s32);
extern s32 func_80030200(SVECTOR *, SVECTOR *);

typedef struct { u8 pad[0x20]; SVECTOR sv; u8 pad28[0x18]; VECTOR v; } ScrD5;
#define SCR_SV (&scr->sv)
#define SCR_V (&scr->v)
#define CLAMP(v) ((v) < -0x7F ? -0x7F : ((v) > 0x7F ? 0x7F : (v)))

void GalaxyMonkey_HowToScriptSticks_8013D5B0(void) {
    s32 lx, ly, rx, ry;
    s32 d;
    s32 e;
    s8 va, vb, vc, vd;
    s32 t;
    ScrD5 *scr = (ScrD5 *)0x1F800000;

    lx = 0;
    ly = 0;
    rx = 0;
    ry = 0;
    do {} while (0);
    if (D_800EC410_game.frame < 0x80) goto A;
    if (D_800EC410_game.frame < 0x100) goto B;
    if (D_800EC410_game.frame < 0x280) goto C;
    if (D_800EC410_game.frame < 0x380) goto D;
    if (D_800EC410_game.frame == 0x3A0 || D_800EC410_game.frame == 0x460) {
        SCR_V->vx = 0x600;
        SCR_V->vy = D_8013FDB0_ships.unk28;
        SCR_V->vz = D_8013FDB0_ships.unk2C;
        SCR_SV->vx = 0x1000;
        SCR_SV->vy = 0;
        SCR_SV->vz = 0;
        GalaxyMonkey_SpawnPowerUp_8013B8F8(1, SCR_V, SCR_SV);
    }
    if (D_800EC410_game.frame < 0x480) goto E;
    GalaxyMonkey_HowToMovePointer_8013D07C(0);
    if (D_800EC410_game.frame < 0x680) {
        rx = func_8002FB70(D_800EC410_game.frame << 5) >> 5;
        ry = func_8002FC40(D_800EC410_game.frame << 5) >> 5;
    }
CL:
    t = CLAMP(ly);
    goto REST;
E:
    GalaxyMonkey_HowToMovePointer_8013D07C(3);
    goto CL;
D:
    rx = func_8002FB70(D_800EC410_game.frame << 5) >> 5;
    ry = func_8002FC40(D_800EC410_game.frame << 5) >> 5;
    GalaxyMonkey_HowToMovePointer_8013D07C(2);
    goto CL;
C:
    lx = func_8002FB70(D_800EC410_game.frame << 5) >> 5;
    ly = func_8002FC40(D_800EC410_game.frame << 5) >> 5;
    goto L1;
B:
    lx = func_8002FB70(D_800EC410_game.frame << 5) >> 5;
    goto L1;
A:
    ly = func_8002FB70(D_800EC410_game.frame << 5) >> 5;
L1:
    GalaxyMonkey_HowToMovePointer_8013D07C(1);
    goto CL;
REST:
    ly = t;
    lx = CLAMP(lx);
    va = Math_StepToward_800463C4(D_8013F417_howToStickX, lx, 0x20);
    D_8013FC38_players.unk22 = va;
    D_8013F417_howToStickX = va;
    vb = Math_StepToward_800463C4(D_8013F418_howToStickY, ly, 0x20);
    D_8013FC38_players.unk23 = vb;
    D_8013F418_howToStickY = vb;
    ry = CLAMP(ry);
    rx = CLAMP(rx);
    vc = Math_StepToward_800463C4(D_8013F419_howToAimX, rx, 0x20);
    D_8013FC38_players.unk20 = vc;
    D_8013F419_howToAimX = vc;
    vd = Math_StepToward_800463C4(D_8013F41A_howToAimY, ry, 0x20);
    D_8013FC38_players.unk21 = vd;
    D_8013F41A_howToAimY = vd;
    SCR_SV->vy = vd;
    SCR_SV->vz = 0;
    SCR_SV->vx = D_8013F419_howToAimX;
    d = func_80030200(SCR_SV, &D_8013FC38_players.unk2C) / 128;
    d = d > 20 ? d - 21 : 0;
    d = d * 127 / 106;
    if (d < 128) e = d; else e = 127;
    D_8013FC38_players.unk36 = e;
}
