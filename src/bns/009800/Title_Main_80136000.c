#include "ctx.h"
#include "tag24.h"

typedef struct {
    s16 x, y, w, h;
} Rect16;

typedef struct Elem {
    u8 unk00[0x18];
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C[0x5C - 0x1C];
    u8 unk5C[0x70 - 0x5C];
    u8 unk70[0x4078 - 0x70];
} Elem;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 tpage;
    u8 r, g, b, code;
    u32 xy;
    u16 uv;
    u16 clut;
    u32 wh;
} SprtT;

typedef struct Main {
    s32 unk00;
    SprtT *prim;
    u32 unk08;
    s32 unk0C;
    Elem elems[2];
    u8 unk8100[0x28];
    s16 unk8128;
    u8 pad812A[4];
    u16 unk812E;
    u8 pad8130[0x32];
    s16 unk8162;
    u16 unk8164;
} Main;

typedef struct {
    s32 unk0[7];
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Unk800EC060;

extern Main D_800EC410;
extern Unk800EC060 D_800EC060;
extern u8 D_80137848[];
extern s32 D_80137830_subState;
extern s16 D_80137838_fadeState;
extern s16 D_8013783A_fadeLevel;
extern s16 D_8013783C_idleTimer;
extern s32 D_800A8B38_demoPlaying;

extern void func_8005D00C(void);
extern void func_8005CE24(void);
extern void func_8002FB10(s32);
extern void func_80028870(void *, s32, s32, s32);
extern void func_800286EC(s32);
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void func_8002E540(s32);
extern void Title_LoadModels_80136AC0(s32);
extern void func_80069560(void);
extern void func_80032418(void);
extern void func_80015D78(s32, s32, s32, s32);
extern void func_80013254(s32);
extern void func_8005DF78(void);
extern void func_8008C470(void);
extern s32 Title_Fade_801374FC(void);
extern s32 Title_Update_80136C5C(void);
extern void Sound_FadeOutBGM_800876E4(void);
extern void Title_DrawScene_8013674C(void);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void func_800870A8(s32);
extern void func_80010B50(u16);
extern void Load_StartTable_80011104(s32, u16);

/* Title screen (game mode 3, module bns.009800): LOAD GAME / NEW GAME.
 * Exits, checked in PCSX-Redux 2026-09-29 where marked (*):
 *   -6  LOAD GAME   -> mode 0xE  (memory card screen, bns.00E000) (*)
 *   -3  NEW GAME    -> mode 0x1A (opening cutscene, bns.000000), fades to white (*)
 *   -9  idle for 0x709 loop passes (each is 2 VSyncs) -> mode 0x24 with the next
 *       of 5 rooms 0x63..0x67, which looks like the attract demo
 *   -4/-5/-8/-10 -> modes 6 / 5 (Sound Test) / 0x1B / 0x22, reachable only from
 *       sub-states nothing in this module sets (debug leftovers). */
s32 Title_Main_80136000(void) {
    Rect16 r;
    s32 ret;
    s32 idx;
    s32 v;
    s32 k;
    SprtT *p;
    u32 *ot;

    r.w = 0x180;
    r.x = 0;
    r.y = 0;
    r.h = 0x200;
    func_8005D00C();
    func_8005CE24();
    func_8002FB10(0x148);
    func_80028870(&r, 0xFF, 0xFF, 0xFF);
    func_800286EC(0);
    D_800EC410.elems[1].unk18 = 1;
    D_800EC410.elems[0].unk18 = 1;
    D_800EC410.unk0C = 0;
    Load_StartList_80011194(D_80137848);
    while (Load_Poll_800116C0() >= 0) {
        Cd_Manage_800125B8();
        func_8002E540(2);
    }
    Title_LoadModels_80136AC0(0x80154000);
    func_80069560();
    D_800EC060.unk24 = 0xF000;
    D_800EC060.unk28 = 0x600;
    D_800EC060.unk2C = 0x4000;
    D_800EC060.unk1C = 0;
    func_80032418();
    func_80015D78(0, 0, 0, 0);
    D_80137830_subState = 0;
    D_8013783A_fadeLevel = 0x1E;
    D_8013783C_idleTimer = 0;
    D_80137838_fadeState = 0;
    D_800A8B38_demoPlaying = 0;
    while (1) {
        func_80013254(2);
        func_8005DF78();
        func_8008C470();
        if (Title_Fade_801374FC() < 0) {
            break;
        }
        v = Title_Update_80136C5C();
        if (v < 0 && D_80137838_fadeState == 1) {
            ret = v;
            if (ret == -3) {
                D_80137838_fadeState = 3;
            } else {
                D_80137838_fadeState = 2;
            }
        }
        D_8013783C_idleTimer++;
        if (D_80137838_fadeState == 1 && D_8013783C_idleTimer >= 0x709) {
            ret = -9;
            D_80137838_fadeState = 2;
            Sound_FadeOutBGM_800876E4();
        }
        p = D_800EC410.prim;
        ot = (u32 *)D_800EC410.elems[D_800EC410.unk0C].unk70;
        p->len = 5;
        p->tpage = 0xE1000229;
        p->code = 0x65;
        p->xy = 0xD40040;
        p->wh = 0x100100;
        p->uv = 0x8000;
        p->clut = 0x3CB7;
        addPrim24m(ot, p);
        p++;
        p->len = 5;
        p->tpage = 0xE10002A9;
        p->code = 0x65;
        p->xy = 0x180040;
        p->wh = 0x800100;
        p->uv = 0;
        p->clut = 0x3F98;
        addPrim24m(ot, p);
        p++;
        D_800EC410.prim = p;
        Title_DrawScene_8013674C();
        func_800286EC(0);
        func_8002E540(2);
        idx = D_800EC410.unk0C;
        D_800EC410.unk00 = D_800EC410.unk00 + 1;
        func_80028F1C(D_800EC410.elems[idx].unk5C);
        func_80028D50(&D_800EC410.elems[D_800EC410.unk0C]);
        func_80028CE0(&D_800EC410.elems[D_800EC410.unk0C].unk70[0x3FFC]);
    }
    func_800286EC(0);
    func_8002E540(0);
    func_800870A8(1);
    if (ret == -3) {
        func_80028870(&r, 0xFF, 0xFF, 0xFF);
    } else {
        func_80028870(&r, 0, 0, 0);
    }
    func_800286EC(0);
    switch (ret) {
    case -1:
        D_800EC410.unk8128 = 0xD;
        break;
    case -2:
        D_800EC410.unk8128 = 0xB;
        break;
    case -3:
        D_800EC410.unk8128 = 0x1A;
        D_800EC410.unk8162 = 0;
        break;
    case -4:
        D_800EC410.unk8128 = 6;
        break;
    case -5:
        D_800EC410.unk8128 = 5;
        break;
    case -6:
        D_800EC410.unk8128 = 0xE;
        break;
    case -8:
        D_800EC410.unk8128 = 0x1B;
        break;
    case -9:
        k = D_800EC410.unk8164 + 1;
        k %= 5;
        D_800EC410.unk812E = k + 0x63;
        D_800EC410.unk8128 = 0x24;
        D_800EC410.unk8164 = k;
        func_80010B50(D_800EC410.unk812E);
        Load_StartTable_80011104(1, D_800EC410.unk812E);
        while (Load_Poll_800116C0() == 0) {
            Cd_Manage_800125B8();
            func_8002E540(2);
        }
        break;
    case -10:
        D_800EC410.unk8128 = 0x22;
        break;
    }
    return 0;
}
