#include "ctx.h"

typedef struct {
    u8 pad0[0x8128];
    s16 unk8128;
    u8 pad1[4];
    s16 unk812E;
    u8 pad2[0x8162 - 0x8130];
    u16 unk8162;
} Gfx;

extern Gfx D_800EC410;

extern void func_8002E540(s32);
extern void func_80136074(s32);
extern void Load_StartTable_80011104(s32, s32);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void func_80096620(s32);
extern void func_80096440(s32, s32);

/* Story cutscenes (mode 0x1A; module bns.000000). Plays scene D_800EC410+0x8162
 * with func_80136074, then routes by scene: 0 -> mode 8 room 1 (NEW GAME
 * intro, then the Ancient Plain briefing; checked in PCSX-Redux), 1 / 5 ->
 * Time Station, 2 -> title (set by the boot sequence), 3 -> play room 0x4E,
 * 4 -> mode 0x1D, 6 -> mode 0x23 (memory card), 7 -> mode 0xA room 6 (Jungle
 * River), 8 -> play room 0x56. */
s32 Cutscene_Main_80137B40(void) {
    func_8002E540(2);
    func_80136074(D_800EC410.unk8162);
    Load_StartTable_80011104(0, 0xC);
    for (;;) {
        if (Load_Poll_800116C0() != 0) {
            break;
        }
        Cd_Manage_800125B8();
        func_8002E540(2);
    }
    switch (D_800EC410.unk8162) {
    case 0:
        D_800EC410.unk8128 = 8;
        D_800EC410.unk812E = 1;
        break;
    case 1:
        D_800EC410.unk8128 = 0xD;
        func_80096620(1);
        break;
    case 2:
        D_800EC410.unk8128 = 3;
        break;
    case 3:
        D_800EC410.unk8128 = 0xB;
        D_800EC410.unk812E = 0x4E;
        Load_StartTable_80011104(1, 0x4E);
        for (;;) {
            if (Load_Poll_800116C0() != 0) {
                break;
            }
            Cd_Manage_800125B8();
            func_8002E540(2);
        }
        break;
    case 4:
        D_800EC410.unk8128 = 0x1D;
        func_80096620(4);
        break;
    case 5:
        D_800EC410.unk8128 = 0xD;
        func_80096620(5);
        break;
    case 6:
        D_800EC410.unk8128 = 0x23;
        break;
    case 7:
        func_80096440(0xB, 5);
        D_800EC410.unk8128 = 0xA;
        D_800EC410.unk812E = 6;
        break;
    case 8:
        D_800EC410.unk8128 = 0xB;
        D_800EC410.unk812E = 0x56;
        Load_StartTable_80011104(1, 0x56);
        for (;;) {
            if (Load_Poll_800116C0() != 0) {
                break;
            }
            Cd_Manage_800125B8();
            func_8002E540(2);
        }
        break;
    }
    return 0;
}
