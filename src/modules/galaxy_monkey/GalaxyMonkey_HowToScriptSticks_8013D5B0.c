#include "ctx.h"
#include "galaxymonkey.h"
#include "game.h"

extern Game D_800EC410_game;
extern GalaxyBody D_8013FDB0_ships[2];
extern GalaxyPlayers D_8013FC38_players;
extern s8 D_8013F417_howToStickX;
extern s8 D_8013F418_howToStickY;
extern s8 D_8013F419_howToAimX;
extern s8 D_8013F41A_howToAimY;

extern s32 rsin(s32);
extern s32 rcos(s32);
extern void GalaxyMonkey_HowToMovePointer_8013D07C(s32);
extern void GalaxyMonkey_SpawnPowerUp_8013B8F8(s32, VECTOR *, SVECTOR *);
extern s8 Math_StepToward_800463C4(s32, s32, s32);
extern s32 VectorNormalSS(SVECTOR *, SVECTOR *);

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
    // empty do/while(0): keeps the frame-counter load out of the prologue saves; needed for the byte match
    do {} while (0);
    // goto layout: places the ly clamp right after the late-frame branch with the earlier
    // ranges after it in reverse; an if/else chain lays the blocks out in source order.
    // Needed for the byte match
    if (D_800EC410_game.frame < 0x80) goto A;

    if (D_800EC410_game.frame < 0x100) goto B;

    if (D_800EC410_game.frame < 0x280) goto C;

    if (D_800EC410_game.frame < 0x380) goto D;

    if (D_800EC410_game.frame == 0x3A0 || D_800EC410_game.frame == 0x460) {
        SCR_V->vx = 0x600;
        SCR_V->vy = D_8013FDB0_ships[0].posY;
        SCR_V->vz = D_8013FDB0_ships[0].posZ;
        SCR_SV->vx = 0x1000;
        SCR_SV->vy = 0;
        SCR_SV->vz = 0;
        GalaxyMonkey_SpawnPowerUp_8013B8F8(1, SCR_V, SCR_SV);
    }

    if (D_800EC410_game.frame < 0x480) goto E;
    GalaxyMonkey_HowToMovePointer_8013D07C(0);

    if (D_800EC410_game.frame < 0x680) {
        rx = rsin(D_800EC410_game.frame << 5) >> 5;
        ry = rcos(D_800EC410_game.frame << 5) >> 5;
    }
CL:
    t = CLAMP(ly);
    goto REST;
E:
    GalaxyMonkey_HowToMovePointer_8013D07C(3);
    goto CL;
D:
    rx = rsin(D_800EC410_game.frame << 5) >> 5;
    ry = rcos(D_800EC410_game.frame << 5) >> 5;
    GalaxyMonkey_HowToMovePointer_8013D07C(2);
    goto CL;
C:
    lx = rsin(D_800EC410_game.frame << 5) >> 5;
    ly = rcos(D_800EC410_game.frame << 5) >> 5;
    goto L1;
B:
    lx = rsin(D_800EC410_game.frame << 5) >> 5;
    goto L1;
A:
    ly = rsin(D_800EC410_game.frame << 5) >> 5;
L1:
    GalaxyMonkey_HowToMovePointer_8013D07C(1);
    goto CL;
REST:
    ly = t;
    lx = CLAMP(lx);
    va = Math_StepToward_800463C4(D_8013F417_howToStickX, lx, 0x20);
    D_8013FC38_players.pl[0].stick[2] = va;
    D_8013F417_howToStickX = va;
    vb = Math_StepToward_800463C4(D_8013F418_howToStickY, ly, 0x20);
    D_8013FC38_players.pl[0].stick[3] = vb;
    D_8013F418_howToStickY = vb;
    ry = CLAMP(ry);
    rx = CLAMP(rx);
    vc = Math_StepToward_800463C4(D_8013F419_howToAimX, rx, 0x20);
    D_8013FC38_players.pl[0].stick[0] = vc;
    D_8013F419_howToAimX = vc;
    vd = Math_StepToward_800463C4(D_8013F41A_howToAimY, ry, 0x20);
    D_8013FC38_players.pl[0].stick[1] = vd;
    D_8013F41A_howToAimY = vd;
    SCR_SV->vy = vd;
    SCR_SV->vz = 0;
    SCR_SV->vx = D_8013F419_howToAimX;
    d = VectorNormalSS(SCR_SV, &D_8013FC38_players.pl[0].aimDir) / 128;
    d = d > 20 ? d - 21 : 0;
    d = d * 127 / 106;
    if (d < 128) e = d; else e = 127;
    D_8013FC38_players.pl[0].aimMag = e;
}
