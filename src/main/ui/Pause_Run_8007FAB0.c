#include "ctx.h"
#include "hud.h"
#include "game.h"
#include "pad.h"
#include "gadget.h"

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} Digit;

typedef struct {
    s8 state; // pause screen, see Pause_Run_8007FAB0
    s8 toGadgets; // open straight into gadget select
    s16 timer;
} Menu;

typedef struct {
    u8 *s[5];
} Help;

typedef struct {
    s16 x, y, w, h;
} Rect16;

extern Game D_800EC410_game;
extern OtBuf D_800EC490_gameDbOt[];
extern Menu D_800BF034_pause;
extern Pad D_800E53E0_pad;
extern HudPanels D_800F4E70_hudPanels;
extern Gadgets D_800F51E0_gadgets;
extern s8 D_800EC392_heldGadget;
extern u32 D_800F5284_gadgetsOwned[];
extern Help D_800B2678_gadgetHelp[];
extern u8 D_800B2754_exitStagePrompt[];
extern u8 D_800B2768_strEmpty[];
extern u8 D_800B276C_yesLabel[];
extern u8 D_800B2770_noLabel[];
extern u8 D_800B2774_returnLabel[];
extern u8 D_800B2794_retryLabel[];
extern u8 D_800A61C4_strPacketFlow[];
extern GadgetModel D_800EC120_gadgetModels[];
extern GadgetModel D_800EC190_rcRemoteModel[];
extern s32 D_800E7DC0_projVerts[];
extern MATRIX D_800AF180_aspectMatrix;
extern MATRIX D_800E7980_viewMatrix;

extern void Cd_Manage_800125B8(void);
extern void func_80012C70(u8 *, s32, s32);
extern void Pad_Update_80013254(s32);
extern void Model_ProjectRigid_800161E0(GadgetModel *, MATRIX *, s32 *);
extern void Model_Draw_80017CF4(u32 *, s32 *, GadgetModel *);
extern void Model_DrawWireframe_8001C938(u32 *, s32 *, GadgetModel *);
extern void func_800286EC(s32);
extern void func_800289F8(Rect16 *, void *);
extern void func_80028BD8(u32 *, s32);
extern void func_80028CE0(void *);
extern void func_80028D50(void *);
extern void func_80028F1C(void *);
extern void func_8002E540(s32);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void func_80030710(s32, MATRIX *);
extern void func_800308B0(s32, MATRIX *);
extern void func_80030A50(s32, MATRIX *);
extern void func_80030E80(MATRIX *, VECTOR *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void Hud_DrawButtonHints_80046BE4(void);
extern void StageClock_Start_8005DD48(void);
extern void StageClock_Stop_8005DD58(void);
extern s32 StageClock_GetFreeze_8005DD64(void);
extern void Hud_DrawCookies_8005E4D8(void);
extern void Hud_DrawMonkeyIcons_8005F310(s32, s32);
extern void Hud_DrawLivesIcon_8005F62C(s32, s32);
extern void Hud_DrawDigit_8005F7A0(s32, s32, s32);
extern void Hud_DrawNumber_8005F8AC(s32, s32, s32);
extern void Hud_DrawTime_8005F9A8(s32, s32, s32);
extern void Hud_DrawClockIcon_8005FCC4(s32, s32, s32);
extern s32 Hud_DrawChipCount_8005FDA0(void);
extern void Hud_DrawFreezeGauge_8005FFF4(s32);
extern s32 Gadget_CanSwitch_80066FB0(void);
extern s32 Pause_ResumeSounds_80072A2C(void);
extern void Gadget_Switch_8007ACC4(s32, s32);
extern void MagicPunch_Draw_8007CB40(MATRIX *, s32, s32);
extern void Pause_CheatInput_8007F46C(void);
extern u8 *Pause_DrawRingButton_8007F644(s32, s32, s32, s32, u8 *, u32 *);
extern void Pause_BlurReset_8007F890(void);
extern void Pause_UploadBackground_8007F8A8(void);
extern void Pause_BlurStep_8007FA30(void);
extern void Gadget_ReplaceOnButtons_800811D8(s32, s8);
extern void Hud_DrawGadgets_800816F8(void);
extern void Pause_SetLabelLayout_80081C30(s32);
extern void Pause_DrawLabels_80081DE8(void);
extern void Pause_DrawWindow_80081FAC(s32, s32, s32, s32);
extern s32 Pause_ButtonEnabled_800820C4(s32);
extern u8 *Pause_DrawCursor_800821B0(s32, s32, s32);
extern s32 Font_StringWidth_800822C4(u8 *);
extern void func_80082310(s32);
extern void Font_DrawString_8008231C(u8 *, s32, s32, s32);
extern void Pause_StatusScreen_8008242C(void);
extern void Pause_HubStatusScreen_80082ACC(void);
extern void Pause_OptionsInit_80082E10(void);
extern s32 Pause_OptionsScreen_80082E3C(void);
extern void Sound_PlaySE_800878D0(s32);
extern void Mem_Sfree_8008C144(u8 *);
extern u8 *Mem_Smalloc_8008C17C(s32);
extern void DebugText_Reset_8008C470(void);
extern void Text_SetPos_8008DE90(s16, s16);
extern void Text_Print_8008DEA8(u8 *);
extern s32 Text_WidthUntil_8008DF48(u8 *, u16);
extern void Hud_ShowMonkeyPanel_80095324(s32);
extern void Hud_ShowLivesPanel_800956E0(s32, s32);
extern s32 Hud_ShowChipCounter_800959A0(s32);
extern s32 Stage_IsTimed_80097758(void);
extern void Radar_DrawGadgetModel_8009A654(MATRIX *, MATRIX *, SVECTOR *, s32);
extern void StunClub_DrawModel_8009ACD4(MATRIX *, MATRIX *, s16);
extern void func_800A3800(u8 *, ...);

// GAS 2.6 forgot the previous instruction at #NO_APP: no delay-slot fill from an asm block

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }

static inline u32 mk(u32 a, u32 b) { return a | b; }

// The in-game pause screens. Runs its own frame loop until state returns to 0.
// D_800BF034_pause.state (screens checked in PCSX-Redux, 2026-09-29):
//   1  ring of four buttons spins in      2  ring idle, pick a button
//   3  ring spins out, then exits          4  QUIT: "Exit this stage?" Yes / No
//                                             (+ Retry when Stage_IsTimed_80097758())
//  10  SELECT GADGET (Triangle, or Select from gameplay)
//  11  STATUS (Circle): stage number and name, best time, monkeys
//  12  OPTIONS (Cross): vibration, stereo/mono, music, SFX volume
// Returns 3 for QUIT/Yes and 2 for Retry; the in-game loop Game_InGame_8005BF90 then
// calls Game_Transition_8005D130 with 7 or 0x1C.
// Gadget ids 0-7: Stun Club, Time Net, Monkey Radar, Slingshot, Dash Hoop,
// Magic Punch, Propeller, RC Car (from D_800B2678_gadgetHelp).
// D_800F51E0_gadgets+0x88[4] is the gadget on Triangle / Square / Circle / Cross and
// +0xA4 the owned-gadget mask (assigning an unowned one plays SE 0x30).
s32 Pause_Run_8007FAB0(void) {
    MATRIX m;
    MATRIX m2;
    u8 *bufs[2];
    Rect16 rect;
    VECTOR sc;
    SVECTOR v;
    MATRIX m3;
    SVECTOR r;

    u8 *p;
    u32 *ot;
    s32 h;
    s32 i;
    s32 cur;
    s32 ret;
    s32 a;
    s32 w;
    u32 b;

    func_800286EC(0);
    func_8002E540(0);

    func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx ^ 1].disp);
    func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx ^ 1].draw);
    gte_ReadGeomScreen_r(h);
    gte_SetGeomScreen(0x148);
    rect.w = 0x180;
    rect.h = 0x100;
    rect.x = 0;
    rect.y = (D_800EC410_game.bufIdx != 0) << 8;
    func_800289F8(&rect, (void *)0x801A8000);
    func_800286EC(0);
    Pause_BlurReset_8007F890();
    bufs[0] = Mem_Smalloc_8008C17C(0x9000);
    bufs[1] = Mem_Smalloc_8008C17C(0x9000);
    D_800F4E70_hudPanels.flags |= 0x10;
    Hud_ShowMonkeyPanel_80095324(1);
    Hud_ShowLivesPanel_800956E0(1, 0);
    if (Stage_IsTimed_80097758() == 0) {
        Hud_ShowChipCounter_800959A0(1);
    }
    Pause_SetLabelLayout_80081C30(0);
    Pause_SetLabelLayout_80081C30(1);
    func_80082310(1);
    func_800286EC(0);
    func_8002E540(2);
    do {
        Pad_Update_80013254(2);
        D_800EC410_game.bufIdx ^= 1;
        D_800EC410_game.frame++;
        func_80028BD8((u32 *)&D_800EC490_gameDbOt[D_800EC410_game.bufIdx], 0x1000);
        D_800EC410_game.prim = bufs[D_800EC410_game.bufIdx];
        *(u32 *)((u8 *)&D_800EC410_game + D_800EC410_game.bufIdx * sizeof(DrawBuffer) + 0x4080) = 0xFFFFFF;
        ot = (u32 *)&D_800EC490_gameDbOt[D_800EC410_game.bufIdx];
        D_800EC410_game.ot = ot;
        DebugText_Reset_8008C470();
        p = D_800EC410_game.prim;
        if (D_800BF034_pause.toGadgets != 0) {
            D_800BF034_pause.toGadgets = 0;
            if (Pause_ButtonEnabled_800820C4(0) != 0) {
                ret = 0;
                cur = 0;
                D_800BF034_pause.state = 10;
                D_800BF034_pause.timer = 0;
                Pause_SetLabelLayout_80081C30(2);
                StageClock_Start_8005DD48();
            } else {
                D_800BF034_pause.timer = 15;
                D_800BF034_pause.state = 1;
            }
        }
        switch (D_800BF034_pause.state) {
        case 2:
            Pause_CheatInput_8007F46C();
            if (D_800BF034_pause.timer < 0x100) {
                D_800BF034_pause.timer++;
            }
            ret = 0;
            Text_SetPos_8008DE90(0x100, 0xAA);
            Text_Print_8008DEA8(D_800B2774_returnLabel);
            Pause_DrawLabels_80081DE8();
            p = D_800EC410_game.prim;
            for (i = 0; i < 4; i++) {
                a = func_8002FC40(i << 10) / 52;
                p = Pause_DrawRingButton_8007F644(a, func_8002FB70(i << 10) / 74, i, D_800BF034_pause.timer, p, ot);
            }
            if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x20) {
                if (Pause_ButtonEnabled_800820C4(2) != 0) {
                    Sound_PlaySE_800878D0(3);
                    D_800BF034_pause.state = 11;
                    D_800BF034_pause.timer = 0;
                    Pause_SetLabelLayout_80081C30(3);
                }
            }
            if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x80) {
                if (Pause_ButtonEnabled_800820C4(1) != 0) {
                    Sound_PlaySE_800878D0(3);
                    cur = 1;
                    D_800BF034_pause.state = 4;
                    D_800BF034_pause.timer = 0;
                    Pause_SetLabelLayout_80081C30(4);
                }
            }
            if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x10) {
                if (Pause_ButtonEnabled_800820C4(0) != 0) {
                    ret = 0;
                    cur = 0;
                    D_800BF034_pause.state = 10;
                    D_800BF034_pause.timer = 0;
                    Pause_SetLabelLayout_80081C30(2);
                    Sound_PlaySE_800878D0(3);
                }
            }
            if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x40) {
                if (Pause_ButtonEnabled_800820C4(3) != 0) {
                    ret = 0;
                    cur = 0;
                    D_800BF034_pause.state = 12;
                    D_800BF034_pause.timer = 0;
                    Pause_SetLabelLayout_80081C30(5);
                    Sound_PlaySE_800878D0(3);
                    Pause_OptionsInit_80082E10();
                }
            }
            if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0xC00) {
                ret = 0;
                D_800BF034_pause.state = 3;
                D_800BF034_pause.timer = 0;
                Sound_PlaySE_800878D0(1);
            }
            break;
        case 1:
            for (i = 0; i < 4; i++) {
                a = func_8002FC40((D_800BF034_pause.timer << 7) + (i << 10)) / (52 - D_800BF034_pause.timer * 2);
                p = Pause_DrawRingButton_8007F644(a, func_8002FB70((D_800BF034_pause.timer << 7) + (i << 10)) / (74 - D_800BF034_pause.timer * 2), i, 0, p, ot);
            }
            if (--D_800BF034_pause.timer == 0) {
                D_800BF034_pause.state = 2;
            }
            if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x800) {
                D_800BF034_pause.state = 3;
                ret = 0;
                Sound_PlaySE_800878D0(0x10);
            }
            break;
        case 3:
            for (i = 0; i < 4; i++) {
                a = func_8002FC40((D_800BF034_pause.timer << 7) + (i << 10)) / (52 - D_800BF034_pause.timer * 2);
                p = Pause_DrawRingButton_8007F644(a, func_8002FB70((D_800BF034_pause.timer << 7) + (i << 10)) / (74 - D_800BF034_pause.timer * 2), i, 0x20, p, ot);
            }
            if (++D_800BF034_pause.timer >= 0x10) {
                switch (ret) {
                case 1:
                    D_800BF034_pause.state = 11;
                    break;
                case 4:
                    D_800BF034_pause.state = 10;
                    cur = 0;
                    break;
                default:
                    D_800BF034_pause.state = 0;
                    break;
                }
            }
            break;
        case 4:
            D_800EC410_game.prim = p;
            Font_DrawString_8008231C(D_800B2754_exitStagePrompt, (0x180 - Font_StringWidth_800822C4(D_800B2754_exitStagePrompt)) >> 1, 0x64, 2);
            Font_DrawString_8008231C(D_800B2768_strEmpty, (0x180 - Font_StringWidth_800822C4(D_800B2768_strEmpty)) >> 1, 0x78, 2);
            Font_DrawString_8008231C(D_800B276C_yesLabel, (0x180 - Font_StringWidth_800822C4(D_800B276C_yesLabel)) >> 1, 0x8C, 2);
            Font_DrawString_8008231C(D_800B2770_noLabel, (0x180 - Font_StringWidth_800822C4(D_800B2770_noLabel)) >> 1, 0xA0, 2);
            if (Stage_IsTimed_80097758() != 0) {
                Font_DrawString_8008231C(D_800B2794_retryLabel, (0x180 - Font_StringWidth_800822C4(D_800B2794_retryLabel)) >> 1, 0xB4, 2);
            }
            b = D_800E53E0_pad.repeat;
            if (b & 0x5000) {
                Sound_PlaySE_800878D0(0);
                if (b & 0x1000) {
                    cur--;
                } else {
                    cur++;
                }
            }
            if (Stage_IsTimed_80097758() != 0) {
                cur = (cur + 3) % 3;
            } else {
                cur = (cur + 2) & 1;
            }
            w = 0x60;
            switch (cur) {
            case 0:
                w = Font_StringWidth_800822C4(D_800B276C_yesLabel) + 0x30;
                break;
            case 1:
                w = Font_StringWidth_800822C4(D_800B2770_noLabel) + 0x30;
                break;
            case 2:
                w = Font_StringWidth_800822C4(D_800B2794_retryLabel) + 0x30;
                break;
            }
            Pause_DrawCursor_800821B0(0xC0, cur * 20 + 0x8C, w);
            // volatile: keeps this otherwise dead reload of prim (lw before the window
            // draw); needed for the byte match
            p = ((volatile Game *)&D_800EC410_game)->prim;
            Pause_DrawWindow_80081FAC(0x5C, 0x50, 0xC0, Stage_IsTimed_80097758() ? 0x80 : 0x70);
            Pause_DrawLabels_80081DE8();
            p = D_800EC410_game.prim;
            if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x8F0) {
                switch (cur) {
                case 0:
                    D_800BF034_pause.state = 3;
                    ret = 3;
                    Sound_PlaySE_800878D0(3);
                    break;
                case 1:
                    D_800BF034_pause.state = 2;
                    D_800BF034_pause.timer = 0x100;
                    Sound_PlaySE_800878D0(1);
                    break;
                case 2:
                    D_800BF034_pause.state = 3;
                    ret = 2;
                    Sound_PlaySE_800878D0(3);
                    break;
                }
                Pause_SetLabelLayout_80081C30(1);
            }
            break;
        case 10:
            StageClock_Start_8005DD48();
            D_800EC410_game.prim = p;
            for (i = 0; i < 8; i++) {
                s32 col;
                s32 row;
                Help *hp;
                Matrix_Identity_8004639C(&m);
                col = (i % 4) * 3;
                row = (i / 4) * 3;
                m.t[0] = col * 32 - 0x100;
                m.t[1] = row * 32 - 0x40;
                m.t[2] = 0x290;
                func_80030710(0x8C8, &m);
                func_800308B0((D_800EC410_game.frame + i) << 5, &m);
                if (i == cur) {
                    Digit *d;
                    s32 f;
                    s16 x0;
                    s16 y0;
                    s32 yt;
                    s32 y;
                    s32 u;
                    s32 vv;
                    s16 x;
                    u32 t;

                    d = (Digit *)D_800EC410_game.prim;
                    f = D_800EC410_game.frame & 0xF;
                    if (f >= 8) {
                        f = (f - 8) ^ 7;
                    }
                    f >>= 1;
                    x0 = col * 16 + 0x30;
                    yt = row * 16 + 0x40;
                    y0 = yt;
                    y = yt - f;
                    for (vv = 0; vv <= 16; vv += 16) {
                        x = x0 - f;
                        for (u = 0; u <= 16; u += 16) {
                            d->len = 5;
                            d->mode = 0xE100023D;
                            d->code = 0x65;
                            *(u32 *)&d->x = (y << 16) | x;
                            t = (u + 0x80) | 0x70F70000;
                            *(u32 *)&d->u = ((vv + 0x40) << 8) | t;
                            *(u32 *)&d->w = 0x100010;
                            addp(ot, d);
                            d++;
                            x += f + 16 + f;
                        }
                        y += f + 16 + f;
                    }
                    D_800EC410_game.prim = (u8 *)d;
                    if ((1 << i) & D_800F5284_gadgetsOwned[0]) {
                        s32 t;
                        s32 ww;
                        hp = &D_800B2678_gadgetHelp[i];
                        ww = Text_WidthUntil_8008DF48(hp->s[0], 0) / 2 - 0x10;
                        t = x0 << 16;
                        t >>= 16;
                        t -= ww;
                        if (t < 0x10) {
                            t = 0x10;
                        }
                        Text_SetPos_8008DE90(t, y0 + 0x20);
                        Text_Print_8008DEA8(hp->s[0]);
                        Text_SetPos_8008DE90(0x10, 0xA8);
                        Text_Print_8008DEA8(hp->s[1]);
                        Text_SetPos_8008DE90(0x10, 0xB8);
                        Text_Print_8008DEA8(hp->s[2]);
                        Text_SetPos_8008DE90(0x10, 0xC8);
                        Text_Print_8008DEA8(hp->s[3]);
                        Text_SetPos_8008DE90(0x10, 0xD8);
                        Text_Print_8008DEA8(hp->s[4]);
                    }
                } else {
                    sc.vx = 0x800;
                    sc.vy = 0x800;
                    sc.vz = 0x800;
                    func_80030E80(&m, &sc);
                }
                m2 = m;
                func_8002FF70(&D_800AF180_aspectMatrix, &m, &m);
                if ((1 << i) & D_800F5284_gadgetsOwned[0]) {
                    switch (i) {
                    case 0:
                        StunClub_DrawModel_8009ACD4(&m, 0, 0x800);
                        break;
                    case 2:
                        {
                            s32 fr = D_800EC410_game.frame << 6;
                            v.vz = func_8002FC40(fr);
                            v.vx = func_8002FB70(fr);
                        }
                        if (cur == i) {
                            v.vy = 0;
                        } else {
                            v.vy = 0x800;
                        }
                        D_800E7980_viewMatrix = D_800AF180_aspectMatrix;
                        Radar_DrawGadgetModel_8009A654(&m, &m2, &v, D_800EC410_game.frame << 7);
                        break;
                    case 7:
                        Model_ProjectRigid_800161E0(&D_800EC190_rcRemoteModel[0], &m, D_800E7DC0_projVerts);
                        Model_Draw_80017CF4(ot, D_800E7DC0_projVerts, &D_800EC190_rcRemoteModel[0]);
                        m.t[0] += 0x40;
                        func_80030A50(0x800, &m);
                        Model_ProjectRigid_800161E0(&D_800EC190_rcRemoteModel[4], &m, D_800E7DC0_projVerts);
                        Model_Draw_80017CF4(ot, D_800E7DC0_projVerts, &D_800EC190_rcRemoteModel[4]);
                        break;
                    case 5:
                        Matrix_Identity_8004639C(&m3);
                        m3.t[1] = -0xC8;
                        r.vx = 0x400;
                        r.vy = 0;
                        r.vz = 0;
                        func_8002FCE0(&r, &m3);
                        func_8002FF70(&m2, &m3, &m3);
                        MagicPunch_Draw_8007CB40(&m3, 0x555, 0);
                        break;
                    default:
                        Model_ProjectRigid_800161E0(&D_800EC120_gadgetModels[i], &m, D_800E7DC0_projVerts);
                        Model_Draw_80017CF4(ot, D_800E7DC0_projVerts, &D_800EC120_gadgetModels[i]);
                        break;
                    }
                } else {
                    Model_ProjectRigid_800161E0(&D_800EC120_gadgetModels[0], &m, D_800E7DC0_projVerts);
                    Model_DrawWireframe_8001C938(ot, D_800E7DC0_projVerts, &D_800EC120_gadgetModels[0]);
                }
            }
            Text_SetPos_8008DE90(0x114, 0x8A);
            Text_Print_8008DEA8(D_800B2774_returnLabel);
            b = D_800E53E0_pad.held & D_800E53E0_pad.changed;
            p = D_800EC410_game.prim;
            // do/while(0) + break: a handled cursor key skips the gadget keys (a goto
            // version lays the blocks out differently); needed for the byte match
            do {
                if (b & 0xF000) {
                    Sound_PlaySE_800878D0(0);
                    if (b & 0x8000) {
                        cur = (cur & 3) ? cur - 1 : cur + 3;
                        break;
                    }
                    if (b & 0x2000) {
                        cur = ((cur & 3) != 3) ? cur + 1 : cur - 3;
                        break;
                    }
                    if (b & 0x1000) {
                        cur = (cur >> 2) ? cur - 4 : cur + 4;
                        break;
                    }
                    if (b & 0x4000) {
                        cur = (cur >> 2) ? cur - 4 : cur + 4;
                        break;
                    }
                }
                if (b & 0xF0) {
                if (Gadget_CanSwitch_80066FB0() == 0) {
                    Sound_PlaySE_800878D0(0x30);
                } else if (b & 0x10) {
                    if ((1 << ret) & D_800F51E0_gadgets.owned) {
                        if (D_800EC392_heldGadget == D_800F51E0_gadgets.buttons[0]) {
                            Gadget_Switch_8007ACC4(ret, D_800EC392_heldGadget);
                        }
                        Gadget_ReplaceOnButtons_800811D8(ret, D_800F51E0_gadgets.buttons[0]);
                        D_800F51E0_gadgets.buttons[0] = ret;
                        Sound_PlaySE_800878D0(0x24);
                    } else {
                        Sound_PlaySE_800878D0(0x30);
                    }
                } else if (b & 0x80) {
                    if ((1 << ret) & D_800F51E0_gadgets.owned) {
                        if (D_800EC392_heldGadget == D_800F51E0_gadgets.buttons[1]) {
                            Gadget_Switch_8007ACC4(ret, D_800EC392_heldGadget);
                        }
                        Gadget_ReplaceOnButtons_800811D8(ret, D_800F51E0_gadgets.buttons[1]);
                        D_800F51E0_gadgets.buttons[1] = ret;
                        Sound_PlaySE_800878D0(0x24);
                    } else {
                        Sound_PlaySE_800878D0(0x30);
                    }
                } else if (b & 0x20) {
                    if ((1 << ret) & D_800F51E0_gadgets.owned) {
                        if (D_800EC392_heldGadget == D_800F51E0_gadgets.buttons[2]) {
                            Gadget_Switch_8007ACC4(ret, D_800EC392_heldGadget);
                        }
                        Gadget_ReplaceOnButtons_800811D8(ret, D_800F51E0_gadgets.buttons[2]);
                        D_800F51E0_gadgets.buttons[2] = ret;
                        Sound_PlaySE_800878D0(0x24);
                    } else {
                        Sound_PlaySE_800878D0(0x30);
                    }
                } else if (b & 0x40) {
                    if ((1 << ret) & D_800F51E0_gadgets.owned) {
                        if (D_800EC392_heldGadget == D_800F51E0_gadgets.buttons[3]) {
                            Gadget_Switch_8007ACC4(ret, D_800EC392_heldGadget);
                        }
                        Gadget_ReplaceOnButtons_800811D8(ret, D_800F51E0_gadgets.buttons[3]);
                        D_800F51E0_gadgets.buttons[3] = ret;
                        Sound_PlaySE_800878D0(0x24);
                    } else {
                        Sound_PlaySE_800878D0(0x30);
                    }
                }
            }
            } while (0);
            if (cur >= 8) {
                cur %= 8;
            }
            D_800EC410_game.prim = p;
            Hud_DrawGadgets_800816F8();
            ret = cur;
            Pause_DrawLabels_80081DE8();
            Pause_DrawWindow_80081FAC(8, 0x38, 0x100, 0x68);
            Pause_DrawWindow_80081FAC(8, 0xA2, 0x170, 0x50);
            p = D_800EC410_game.prim;
            func_80012C70(p, 0, 0);
            addp(ot + 0xFFE, p);
            p += 0xC;
            if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x800) {
                D_800BF034_pause.state = 2;
                D_800BF034_pause.timer = 0x100;
                Pause_SetLabelLayout_80081C30(1);
                Sound_PlaySE_800878D0(1);
                StageClock_Stop_8005DD58();
            }
            if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x100) {
                ret = 0;
                D_800BF034_pause.state = 3;
                D_800BF034_pause.timer = 0;
                Sound_PlaySE_800878D0(1);
                StageClock_Stop_8005DD58();
            }
            break;
        case 11:
            D_800EC410_game.prim = p;
            if (D_800EC410_game.stageKind == 0xD) {
                Pause_HubStatusScreen_80082ACC();
            } else {
                Pause_StatusScreen_8008242C();
            }
            Pause_DrawLabels_80081DE8();
            if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x8F0) {
                D_800BF034_pause.state = 2;
                D_800BF034_pause.timer = 0x100;
                Pause_SetLabelLayout_80081C30(1);
                Sound_PlaySE_800878D0(1);
            }
            p = D_800EC410_game.prim;
            break;
        case 12:
            D_800EC410_game.prim = p;
            if (Pause_OptionsScreen_80082E3C() == -1) {
                D_800BF034_pause.state = 2;
                D_800BF034_pause.timer = 0x100;
                Pause_SetLabelLayout_80081C30(1);
            }
            p = D_800EC410_game.prim;
            break;
        }
        D_800EC410_game.prim = p;
        if (Stage_IsTimed_80097758() != 0) {
            s32 k;
            Hud_DrawClockIcon_8005FCC4(0x90, 0x20, D_800EC410_game.stageClock);
            Hud_DrawTime_8005F9A8(0xA0, 0x20, D_800EC410_game.stageClock);
            k = StageClock_GetFreeze_8005DD64();
            if (k != 0) {
                Hud_DrawFreezeGauge_8005FFF4(k);
            }
        }
        switch (D_800BF034_pause.state) {
        case 4:
        case 10:
        case 11:
        case 12:
            break;
        default:
            Hud_DrawMonkeyIcons_8005F310(0x136, 0xD0);
            D_800F4E70_hudPanels.unk1C = 0x14;
            Hud_DrawCookies_8005E4D8();
            Hud_DrawLivesIcon_8005F62C(0x14, 0xD0);
            Hud_DrawDigit_8005F7A0(0x34, 0xD8, -1);
            Hud_DrawNumber_8005F8AC(0x4C, 0xD8, D_800EC410_game.lives - 1);
            if (Stage_IsTimed_80097758() == 0) {
                D_800F4E70_hudPanels.chipTimer = 0x51;
                Hud_DrawChipCount_8005FDA0();
            }
            D_800F4E70_hudPanels.hintsOffsetY = -0x1C;
            Hud_DrawButtonHints_80046BE4();
            break;
        }
        p = D_800EC410_game.prim;
        func_80012C70(p, 0, 0);
        addp(ot + 0xFFF, p);
        // the original assembler left the next call's delay slot empty; the fence
        // stops gas filling it with the swl above, needed for the byte match
        gas_fence();
        Cd_Manage_800125B8();
        Pause_BlurStep_8007FA30();
        func_800286EC(0);
        func_8002E540(2);
        func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
        func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        Pause_UploadBackground_8007F8A8();
        {
            u32 *o2 = (u32 *)&D_800EC490_gameDbOt[D_800EC410_game.bufIdx];
            func_80028CE0(o2 + 0xFFF);
        }
        func_80028CE0(&D_800EC410_game.db[D_800EC410_game.bufIdx].otTerm);
        if ((u32)(bufs[D_800EC410_game.bufIdx] + 0x9000) < (u32)D_800EC410_game.prim) {
            func_800A3800(D_800A61C4_strPacketFlow);
        }
        if (D_800BF034_pause.state == 0) {
            gte_SetGeomScreen(h);
            D_800BF034_pause.state = 0;
            func_800286EC(0);
            break;
        }
    } while (1);
    func_8002E540(0);
    Mem_Sfree_8008C144(bufs[0]);
    Mem_Sfree_8008C144(bufs[1]);
    StageClock_Start_8005DD48();
    Pause_ResumeSounds_80072A2C();
    return ret;
}
