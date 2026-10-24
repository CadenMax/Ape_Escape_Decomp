// cutscene_main.c: the cutscene module's entry point (mode 0x1A), 0x80137B40-0x80137D98, Cutscene_Main_80137B40
// alone. One of the developers' original files, a one-function file, recovered from the link layout: 1 nop word of
// padding after Cutscene_ClearScreens_80137AC4 end the object before it; 2 nop words pad it out to a 16-byte
// boundary, ending the object (build/tu-map/bns.tsv). The file name is ours: no string in the module names a source
// file. One setting builds the whole file: GCC 2.8.1 -O2 -G0 with gas.
#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void VSync(s32);
extern void Cutscene_PlayScene_80136074(s32);
extern void Load_StartTable_80011104(s32, s32);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void Save_MarkCutsceneSeen_80096620(s32);
extern void Save_SetProgressByte_80096440(s32, s32);

// Story cutscenes (mode 0x1A; module bns.000000). Plays scene D_800EC410_game+0x8162
// with Cutscene_PlayScene_80136074, then routes by scene: 0 -> mode 8 room 1 (NEW GAME
// intro, then the Ancient Plain briefing; checked in PCSX-Redux), 1 / 5 ->
// Time Station, 2 -> title (set by the boot sequence), 3 -> play room 0x4E,
// 4 -> mode 0x1D, 6 -> mode 0x23 (memory card), 7 -> mode 0xA room 6 (Jungle
// River), 8 -> play room 0x56.
s32 Cutscene_Main_80137B40(void) {
    VSync(2);
    Cutscene_PlayScene_80136074(D_800EC410_game.cutscene);
    Load_StartTable_80011104(0, 0xC);

    for (;;) {
        if (Load_Poll_800116C0() != 0) {
            break;
        }

        Cd_Manage_800125B8();
        VSync(2);
    }

    switch (D_800EC410_game.cutscene) {
    case 0:
        D_800EC410_game.gameMode = 8;
        D_800EC410_game.room = 1;
        break;
    case 1:
        D_800EC410_game.gameMode = 0xD;
        Save_MarkCutsceneSeen_80096620(1);
        break;
    case 2:
        D_800EC410_game.gameMode = 3;
        break;
    case 3:
        D_800EC410_game.gameMode = 0xB;
        D_800EC410_game.room = 0x4E;
        Load_StartTable_80011104(1, 0x4E);

        for (;;) {
            if (Load_Poll_800116C0() != 0) {
                break;
            }

            Cd_Manage_800125B8();
            VSync(2);
        }
        break;
    case 4:
        D_800EC410_game.gameMode = 0x1D;
        Save_MarkCutsceneSeen_80096620(4);
        break;
    case 5:
        D_800EC410_game.gameMode = 0xD;
        Save_MarkCutsceneSeen_80096620(5);
        break;
    case 6:
        D_800EC410_game.gameMode = 0x23;
        break;
    case 7:
        Save_SetProgressByte_80096440(0xB, 5);
        D_800EC410_game.gameMode = 0xA;
        D_800EC410_game.room = 6;
        break;
    case 8:
        D_800EC410_game.gameMode = 0xB;
        D_800EC410_game.room = 0x56;
        Load_StartTable_80011104(1, 0x56);

        for (;;) {
            if (Load_Poll_800116C0() != 0) {
                break;
            }

            Cd_Manage_800125B8();
            VSync(2);
        }
        break;
    }

    return 0;
}
