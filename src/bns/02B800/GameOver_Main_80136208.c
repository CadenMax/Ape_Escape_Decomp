#include "ctx.h"
#include "cd.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    s16 x, y, w, h;
} Rect16;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 tpage;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} SprtT;

typedef struct {
    u8 tag[3];
    u8 len;
    union {
        u32 rgbc;
        struct {
            u8 r, g, b, code;
        } c;
    } u;
    u32 xy;
    u32 wh;
} TileP;

typedef struct {
    s32 unk0[9];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Unk800EC060;

typedef struct {
    u8 pad0[0x10];
    SVECTOR pos;
    SVECTOR tgt;
    u8 pad20[0x14];
    s16 dx, dy, dz;
    s16 steps;
    u8 pad3C[0x20];
    s32 frame;
} Cam;

extern Game D_800EC410_game;
extern Unk800EC060 D_800EC060_roomGrid;
extern Rect16 D_80136DF0_clearRect;
extern s16 D_80136E30_timer;
extern u8 D_80136E34_loadList[];
extern Cam D_80137010_camera;
extern CdManager D_800E3950_cd;

extern void Mem_Init_8008C0FC(void);
extern void Gfx_InitBuffers_8005D00C(void);
extern void func_80028870(void *, s32, s32, s32);
extern void func_800286EC(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void func_8002E540(s32);
extern void GameOver_PickVariant_80136C94(void);
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void Cd_Sync_8001256C(s32);
extern void GameOver_LoadModels_80136780(void);
extern void Sound_StopSEResetVolume_80086248(void);
extern void func_8002FB10(s32);
extern void Light_SetMode_80015D78(s32, s32, s32, s32);
extern void GameOver_LookAt_80136000(SVECTOR *, SVECTOR *);
extern void GameOver_StartCharacterAnim_80136C04(void);
extern void GameOver_PlayVoice_80136C6C(void);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void DebugText_Reset_8008C470(void);
extern void GameOver_DrawSpinModels_801368CC(void);
extern void GameOver_DrawCharacter_80136AA0(void);
extern s32 GameOver_CheckExit_80136724(void);

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24(p, t); }
s32 GameOver_Main_80136208(void) {
    Rect16 r;
    SprtT *p;
    TileP *t;
    u32 *ot;
    u32 *ot2;
    s32 n;
    s32 dx, dy, dz;

    r = D_80136DF0_clearRect;
    Mem_Init_8008C0FC();
    Gfx_InitBuffers_8005D00C();
    func_80028870(&r, 0, 0, 0);
    func_800286EC(0);
    D_800EC410_game.bufIdx = 0;
    func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
    func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
    func_8002E540(0);
    D_80136E30_timer = 0;
    GameOver_PickVariant_80136C94();
    Load_StartList_80011194(D_80136E34_loadList);
    while (Load_Poll_800116C0() >= 0) {
        func_8002E540(2);
        Cd_Manage_800125B8();
    }
    Cd_Sync_8001256C(0);
    GameOver_LoadModels_80136780();
    Sound_StopSEResetVolume_80086248();
    func_8002FB10(0x148);
    Light_SetMode_80015D78(0, 0, 0, 0);
    D_800EC060_roomGrid.unk28 = 0x1000;
    D_800EC060_roomGrid.unk2C = 0x1000;
    D_800EC060_roomGrid.unk24 = 0;
    D_80137010_camera.pos.vx = 0;
    D_80137010_camera.pos.vy = -0x100;
    D_80137010_camera.pos.vz = -0x200;
    D_80137010_camera.dx = 0;
    D_80137010_camera.dy = -0x100;
    D_80137010_camera.dz = -0x200;
    D_80137010_camera.steps = 0x3C;
    D_80137010_camera.tgt.vx = 0;
    D_80137010_camera.tgt.vy = -0x80;
    D_80137010_camera.tgt.vz = 0;
    D_80137010_camera.frame = 0;
    GameOver_LookAt_80136000(&D_80137010_camera.pos, &D_80137010_camera.tgt);
    GameOver_StartCharacterAnim_80136C04();
    GameOver_PlayVoice_80136C6C();
    while (1) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();
        p = (SprtT *)D_800EC410_game.prim;
        ot = D_800EC410_game.ot;
        p->len = 5;
        p->code = 0x65;
        p->y = 0x20;
        p->w = 0xC0;
        p->h = 0x40;
        p->tpage = 0xE1000206;
        p->x = 0x60;
        p->u = 0;
        p->v = 0;
        p->clut = 0x3C1B;
        addp(ot + 0xFFF, p);
        D_800EC410_game.prim = (u8 *)(p + 1);
        GameOver_DrawSpinModels_801368CC();
        GameOver_DrawCharacter_80136AA0();
        t = (TileP *)D_800EC410_game.prim;
        t->u.rgbc = 0;
        t->len = 3;
        t->u.c.code = 0x60;
        t->xy = 0;
        t->wh = 0x1000180;
        ot2 = &D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF];
        addp(ot2, t);
        D_800EC410_game.prim = (u8 *)(t + 1);
        if (GameOver_CheckExit_80136724() < 0 && D_800E3950_cd.state == 0) {
            break;
        }
        func_800286EC(0);
        func_8002E540(0);
        D_800EC410_game.frame++;
        func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
        func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        func_80028CE0(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
        Cd_Manage_800125B8();
        n = D_80137010_camera.steps;
        if (n > 0) {
            dx = (D_80137010_camera.dx - D_80137010_camera.pos.vx) / n;
            dy = (D_80137010_camera.dy - D_80137010_camera.pos.vy) / n;
            dz = (D_80137010_camera.dz - D_80137010_camera.pos.vz) / n;
            n--;
            D_80137010_camera.steps = n;
            D_80137010_camera.pos.vx += dx;
            D_80137010_camera.pos.vy += dy;
            D_80137010_camera.pos.vz += dz;
        }
        GameOver_LookAt_80136000(&D_80137010_camera.pos, &D_80137010_camera.tgt);
        D_80137010_camera.frame++;
    }
    D_800EC410_game.gameMode = 0xD;
    func_80028870(&r, 0, 0, 0);
    func_800286EC(0);
    func_8002E540(0);
    func_80028870(&r, 0, 0, 0);
    func_800286EC(0);
    Gfx_InitBuffers_8005D00C();
    func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
    func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
    func_8002E540(0);
    return 0;
}
