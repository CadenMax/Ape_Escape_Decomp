// main.c: the game's top-level loop (Game_Main: the mode table, loading each mode's KKIIDDZZ overlay into the
// overlay slot and calling its handler) and an empty mode handler, 0x8005BDE0-0x8005BF0C, Game_Main ..
// Game_ModeStub04 in address order. One of the developers' original files, recovered from the link layout:
// nop padding closes the text on both sides (1 word after Cutscene_EndRoomFixup, 1 before Gfx_ResetScreen at
// 0x8005BF10); its data (the mode table D_800AFB10_modeTable) starts on a 16-byte boundary after 12 bytes of
// padding (build/tu-map/main.tsv). The file name is ours, from Game_Main; no string names it.
#include "ctx.h"
#include "game.h"
#include "cd.h"

// An entry of the game mode table D_800AFB10_modeTable, indexed by Game.gameMode.
typedef struct GameModeEntry {
    s32 (*handler)(void);               // mode handler
    s32 fileId;                         // KKIIDDZZ overlay read to 0x80136000; < 0 none
} GameModeEntry;

extern GameModeEntry D_800AFB10_modeTable[];

extern void Gcc_main_800143D0(void);
extern void SetVideoMode(s32);
extern void Game_InitSystem_8005CD70(void);
extern s32 Cd_ReadFile_800112E4(s32 file, s32 dst);
extern void Cd_Sync_8001256C(s32);
extern s32 Load_StartTable_80011104(s32 kind, s32 n);
extern void Cd_Manage_800125B8(void);
extern void VSync(s32);

// The game's top-level loop, jumped to from the crt0 entry. The current game
// mode is D_800EC410_game+0x8128 (starts at 0). For each mode, D_800AFB10_modeTable
// gives { handler, file id }: a file id >= 0 is a KKIIDDZZ overlay, read to the
// overlay slot 0x80136000 before the handler runs. Handlers set the next mode
// and return. Full mode list: docs/game-modes.md.
s32 Game_Main_8005BDE0(void) {
    // never used: reserves its bytes of the frame, which the other locals' stack offsets need; needed for the byte match
    s32 unused[2];
    s32 temp;

    Gcc_main_800143D0();
    SetVideoMode(1);
    Game_InitSystem_8005CD70();
    D_800EC410_game.gameMode = GAME_MODE_BOOT;
    do {
        temp = D_800AFB10_modeTable[D_800EC410_game.gameMode].fileId;
        if (temp >= 0) {
            Cd_ReadFile_800112E4(temp, 0x80136000);
            Cd_Sync_8001256C(0);
        }

        if (D_800EC410_game.gameMode == GAME_MODE_TIME_STATION) {
            if ((D_800EC410_game.transitionReq.h == TRANSITION_ARCADE) || (D_800EC410_game.transitionReq.h == TRANSITION_GALAXY_MONKEY)) {
                D_800EC410_game.room = ROOM_SELECT4;
            } else {
                D_800EC410_game.room = ROOM_SELECT1;
            }

            Load_StartTable_80011104(1, D_800EC410_game.room);

            while (Load_Poll_800116C0() == 0) {
                Cd_Manage_800125B8();
                VSync(2);
            }
        }

        if (D_800AFB10_modeTable[D_800EC410_game.gameMode].handler() < 0) {
            return 0;
        }

        Cd_Manage_800125B8();
    } while (1);
}

// Game_ModeStub04_8005BF04 - verified byte-identical
int Game_ModeStub04_8005BF04(void) {
    return 0;
}
