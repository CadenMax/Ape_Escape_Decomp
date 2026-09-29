#include "ctx.h"

typedef struct DrawBuf {
    /* 0x00 */ u8 draw[0x5C];
    /* 0x5C */ u8 disp[0x14];
    /* 0x70 */ u8 ot[0x4078 - 0x70];
} DrawBuf;

typedef struct GameState {
    /* 0x0000 */ s32 unk0;
    /* 0x0004 */ s32 unk4;
    /* 0x0008 */ u32 *unk8;
    /* 0x000C */ s32 unkC;
    /* 0x0010 */ DrawBuf db[2];
    /* 0x8100 */ s32 unk8100;
    /* 0x8104 */ u8 pad8104[0x24];
    /* 0x8128 */ u16 unk8128;
    /* 0x812A */ u16 unk812A;
    /* 0x812C */ u16 unk812C;
    /* 0x812E */ u16 unk812E;
    /* 0x8130 */ u16 unk8130;
    /* 0x8132 */ u16 unk8132;
    /* 0x8134 */ u16 unk8134;
    /* 0x8136 */ u8 pad8136[6];
    /* 0x813C */ u16 unk813C;
    /* 0x813E */ u16 unk813E;
    /* 0x8140 */ u8 pad8140[4];
    /* 0x8144 */ u16 unk8144;
    /* 0x8146 */ u8 pad8146[0x12];
    /* 0x8158 */ u16 unk8158;
    /* 0x815A */ u16 unk815A;
    /* 0x815C */ u8 pad815C[6];
    /* 0x8162 */ u16 unk8162;
    /* 0x8164 */ u8 pad8164[2];
    /* 0x8166 */ u16 unk8166;
    /* 0x8168 */ u8 pad8168[0x150];
    /* 0x82B8 */ s32 unk82B8;
} GameState;

typedef struct PadInfo {
    u8 pad[0x158];
    s32 unk158;
    s32 unk15C;
    s32 unk160;
} PadInfo;

extern GameState D_800EC410;
extern u16 D_800AE9D0;
extern u16 D_800AE9D2;
extern s32 D_800A8B38_demoPlaying;
extern u8 D_800AFC40[];
extern u32 D_800F51E0_gadgets;
extern void (*D_800B4E8C)(s32);
extern void (*D_800B4E90)(s32);
extern s32 D_800F5B50;
extern s32 D_800B9870;
extern u32 D_800EC2F0;
extern PadInfo D_800E53E0;

extern void func_8005BF10(void);
extern void Game_Transition_8005D130(s32, s32, s32);
extern void func_8005DE10(void);
extern void func_80013254(s32);
extern void func_8005D8C0(void);
extern s32 Pause_Update_80082268(void);
extern void func_8005DF78(void);
extern void DebugMenu_Run_8007D590(void);
extern void func_8008E02C(void);
extern void func_8009B8DC(void);
extern void func_8008C470(void);
extern s32 func_80079B70(void);
extern void func_8008231C(void *, s32, s32, s32);
extern void Camera_Update_80047BF0(void);
extern void func_80015D78(s32, s32, s32, s32);
extern void func_80063688(void);
extern void Player_Update_800607E0(void);
extern void func_8009B7A8(void);
extern void RCCar_Update_80099588(void);
extern void RCCar_Draw_80099BC0(void);
extern void func_80084B70(void);
extern void Zako_Update_80050C54(void);
extern void Monkeys_Update_80042E38(void);
extern void func_8005AD08(void);
extern void func_80043AAC(void);
extern void func_80084668(void);
extern void func_80071A58(void);
extern void func_80016F54(void);
extern void Effects_Update_80069C4C(void);
extern void func_8006AA58(void);
extern void func_800984C8(void);
extern void func_80088B98(void);
extern void func_8005B6AC(void);
extern void func_80067B50(void);
extern void func_800724DC(void);
extern void func_80086944(void);
extern void func_8005E120(void);
extern void func_80069258(void);
extern s32 func_8002E540(s32);
extern s32 func_8005DCA8(void);
extern s32 func_8004D124(void);
extern void func_8007298C(void);
extern void Pause_Open_8007F5CC(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void func_800286EC(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(u32 *);
extern s32 func_8007F634(void);
extern void func_8005DF10(void *, void *, u32 *, s32);
extern void func_8005DEBC(void);
extern void func_800870A8(s32);
extern void func_8007CA70(void);
extern void func_800964BC(s32, s32);
extern void func_80087534(void);
extern void func_800962B0(void);
extern void func_80095C1C(void);
extern s32 Stage_IsTimed_80097758(void);
extern void func_80095DCC(void);
extern void Minigame_Run_80011A2C(s32);
extern void func_80095E24(void);
extern void func_80097900(void);
extern void func_800979DC(void);
extern u16 Level_FirstRoom_8009772C(s32);
extern void Cd_ReadFile_800112E4(s32, s32);
extern void func_8001256C(s32);
extern void Sound_LoadBank_80086D84(s32);
extern void Load_StartTable_80011104(s32, s32);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);

// Handler for every in-game mode (0xB stage, 0xD Time Station, 0x11, 0x13 time
// attack, 0x18 race briefing follow-up, 0x22, 0x24 demo). Enters room
// D_800EC410+0x812E, runs frames (pause via Pause_Update / Pause_Open on Start
// or Select) until the transition started by Game_Transition_8005D130 ends,
// then turns the exit reason into the next game mode, e.g. 8 -> results
// (0xC, or 0x19 / 0x14 when Stage_IsTimed), 7 -> level select 9, 9 -> game
// over 0xF.
s32 Game_InGame_8005BF90(void) {
    s32 t;
    u32 pad;
    u16 id;

    func_8005BF10();
    Game_Transition_8005D130(1, D_800EC410.unk812E, 0);
    func_8005DE10();
    for (;;) {
        func_80013254(1);
        D_800AE9D0 = D_800AE9D0 * 5 + 1;
        D_800AE9D2 = D_800AE9D2 * 5 + 1;
        if ((D_800EC410.unk8134 & 0xFF) == 6) {
            func_8005D8C0();
        } else {
            switch (Pause_Update_80082268()) {
            case 1:
            case 0:
                break;
            case 3:
                Game_Transition_8005D130(7, D_800EC410.unk812E, D_800EC410.unk8132);
                break;
            case 2:
                Game_Transition_8005D130(0x1C, D_800EC410.unk812E, D_800EC410.unk8132);
                break;
            }
            func_8005DF78();
            DebugMenu_Run_8007D590();
            func_8008E02C();
            func_8009B8DC();
            D_800EC410.unk0++;
            func_8008C470();
            if (func_80079B70() < 0) {
                break;
            }
            if (D_800A8B38_demoPlaying != 0 && (D_800EC410.unk0 & 0x10)) {
                func_8008231C(D_800AFC40, 0x12C, 0xD2, 2);
            }
            Camera_Update_80047BF0();
            func_80015D78(1, 0, 0, 0);
            if (D_800EC410.unk8100 & 1) {
                func_80063688();
            } else {
                Player_Update_800607E0();
            }
            if (D_800F51E0_gadgets & 0xC) {
                if (D_800F51E0_gadgets & 8) {
                    if (D_800EC410.unk8158 != 3) {
                        D_800B4E8C(0);
                        func_8009B7A8();
                    }
                } else {
                    if (D_800EC410.unk8158 != 1) {
                        D_800B4E90(0);
                        func_8009B7A8();
                    }
                }
            }
            if (D_800F5B50 != 0) {
                if (!(D_800EC410.unk8100 & 1)) {
                    RCCar_Update_80099588();
                }
                RCCar_Draw_80099BC0();
            }
            func_80084B70();
            Zako_Update_80050C54();
            Monkeys_Update_80042E38();
            func_8005AD08();
            func_80043AAC();
            func_80084668();
            func_80071A58();
            func_80016F54();
            Effects_Update_80069C4C();
            func_8006AA58();
            func_800984C8();
            func_80088B98();
            func_8005B6AC();
            func_80067B50();
            if (D_800EC410.unk8158 != 8 && D_800EC410.unk8158 != 0xD && !(D_800EC410.unk8100 & 1)) {
                func_800724DC();
            }
            func_80086944();
            func_8005D8C0();
            func_8005E120();
            func_80069258();
            t = func_8002E540(1) - D_800EC410.unk82B8;
            D_800B9870 = t;
            if (t <= 0) {
                D_800B9870 = t + 0xFFFF;
            }
        }
        if (func_8005DCA8() != 0 && func_8004D124() == 0 && D_800EC410.unk815A != 0xB && (D_800EC2F0 >> 28) != 8) {
            pad = D_800E53E0.unk160 & D_800E53E0.unk158;
            if (pad & 0x800) {
                func_8007298C();
                Pause_Open_8007F5CC(1);
                Sound_PlaySE_800878D0(2);
            } else if ((pad & 0x100) && D_800EC410.unk812C != 7 && D_800EC410.unk812C != 0xE) {
                func_8007298C();
                Pause_Open_8007F5CC(0xA);
                Sound_PlaySE_800878D0(2);
            }
        }
        if ((D_800EC410.unk8134 & 0xFF) == 6) {
            func_800286EC(0);
            func_8002E540(2);
            if (D_800EC410.unk813E != 0) {
                func_80028F1C(D_800EC410.db[D_800EC410.unkC].disp);
                func_80028D50(D_800EC410.db[D_800EC410.unkC].draw);
                D_800EC410.unk813E = 0;
            } else {
                func_80028F1C(D_800EC410.db[D_800EC410.unk813C].disp);
                func_80028D50(D_800EC410.db[D_800EC410.unk813C ^ 1].draw);
            }
            func_80028CE0(D_800EC410.unk8 + 0xFFF);
        } else {
            if (func_8007F634() != 0) {
                *D_800EC410.unk8 |= 0xFFFFFF;
            }
            func_8005DF10(D_800EC410.db[D_800EC410.unkC].draw, D_800EC410.db[D_800EC410.unkC].disp, D_800EC410.unk8 + 0xFFF, 0);
        }
    }
    func_8005DEBC();
    if (D_800EC410.unk812A != 3) {
        func_800870A8(1);
    }
    id = D_800EC410.unk812E;
    if (id == 0x13 || id == 0x24 || (u32)(id - 0x5C) < 7) {
        func_8007CA70();
    }
    switch (D_800EC410.unk8134) {
    case 8:
        if (D_800EC410.unk812A == 3) {
            func_800964BC(D_800EC410.unk812E, 8);
            func_80087534();
        }
        func_800962B0();
        func_80095C1C();
        if (Stage_IsTimed_80097758() != 0) {
            if (D_800EC410.unk8128 == 0x13) {
                if (D_800EC410.unk812A != 3) {
                    D_800EC410.unk8128 = 0x14;
                } else {
                    D_800EC410.unk8128 = 0x19;
                }
            } else {
                D_800EC410.unk8128 = 0x19;
            }
        } else {
            D_800EC410.unk8128 = 0xC;
        }
        break;
    case 29:
        func_80095C1C();
        D_800EC410.unk8128 = 0x1E;
        break;
    case 9:
        D_800EC410.unk8144 = 5;
        func_80095C1C();
        D_800EC410.unk8128 = 0xF;
        break;
    case 21:
        func_80095DCC();
        Minigame_Run_80011A2C(D_800EC410.unk8166);
        D_800EC410.unk8128 = 0xD;
        break;
    case 30:
        func_80095DCC();
        D_800EC410.unk8128 = 0x21;
        break;
    case 23:
        func_80095DCC();
        func_80095E24();
        D_800EC410.unk8128 = 0x15;
        break;
    case 22:
        func_80097900();
        func_80095C1C();
        func_800979DC();
        break;
    case 26:
        func_800964BC(D_800EC410.unk812E, 0x1A);
        func_80095C1C();
        func_80087534();
        D_800EC410.unk8128 = 0x19;
        break;
    case 7:
        if (D_800EC410.unk8128 == 0xB) {
            func_80095C1C();
        } else if (D_800EC410.unk8128 == 0x13) {
            func_80095E24();
        } else if (D_800EC410.unk8128 == 0x18) {
            func_800964BC(D_800EC410.unk812E, 7);
            func_80095C1C();
            D_800EC410.unk8128 = 0xD;
            break;
        } else if (D_800EC410.unk8128 == 0xD) {
            if ((u32)(D_800EC410.unk812E - 0x5C) < 7) {
                D_800EC410.unk8128 = 0xD;
                break;
            }
            func_80095DCC();
        }
        D_800EC410.unk8128 = 9;
        break;
    case 27:
        if (D_800EC410.unk8128 == 0xB) {
            func_80095C1C();
        } else if (D_800EC410.unk8128 == 0x13) {
            func_80095E24();
        }
        D_800EC410.unk8128 = 0x1A;
        D_800EC410.unk8162 = 3;
        break;
    case 31:
        func_80095DCC();
        D_800EC410.unk8128 = 0x1A;
        D_800EC410.unk8162 = 8;
        break;
    case 28:
        func_80095E24();
        if ((u16)(D_800EC410.unk812C - 0x18) < 6) {
            D_800EC410.unk812C = 0x18;
        }
        id = Level_FirstRoom_8009772C(D_800EC410.unk812C);
        D_800EC410.unk812E = id;
        if (id == 0x13 || id == 0x24) {
            func_800870A8(1);
            func_8002E540(0);
            Cd_ReadFile_800112E4(0x1B, 0x80146000);
            func_8001256C(0);
            Sound_LoadBank_80086D84(2);
        }
        Load_StartTable_80011104(1, D_800EC410.unk812E);
        while (Load_Poll_800116C0() == 0) {
            Cd_Manage_800125B8();
            func_8002E540(2);
        }
        break;
    case 32:
        D_800EC410.unk8128 = 0x1A;
        D_800EC410.unk8162 = 2;
        break;
    case 34:
        D_800EC410.unk8128 = 3;
        break;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 24:
    case 25:
    case 33:
    default:
        func_80095C1C();
        D_800EC410.unk8128 = 0xD;
        break;
    }
    func_800286EC(0);
    func_8002E540(0);
    return 0;
}
