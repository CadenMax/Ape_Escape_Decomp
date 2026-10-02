#include "ctx.h"
#include "game.h"

typedef struct {
    u8 pad0[0x20];
    void *s_addr;                       // EXEC stack address
    s32 s_size;                         // EXEC stack size
    u8 pad1[0x18];
} Struct11A2C;

extern Game D_800EC410_game;
extern s8 D_800A85E8_minigameFiles[];

extern u16 *Save_MinigameData_800119F4(s32);
extern void Sound_SaveVolume_800865B4(void);
extern void Cd_LoadExe_80011C1C(s32, Struct11A2C *);
extern void Game_ShutdownSystem_8005CEE0(void);
extern void func_8002F230(void);
extern void func_8002F920(Struct11A2C *, s32, s32);
extern void func_80028370(s32);
extern void func_800284E4(s32);
extern void Game_InitSystem_8005CD70(void);
extern void Sound_RestoreVolume_800865D4(void);
extern void Load_NowLoading_80011754(void);

// Runs mini-game `id` as a separate executable and comes back: loads HED file
// D_800A85E8_minigameFiles[id] (0x55 = a copy of MINI1.EXE, ski; 0x56 = MINI2.EXE,
// boxing; both byte-identical to the disc's EXE files) with Cd_LoadExe, then
// Exec()s it with its stack at 0x801EFFF0. Passes the stereo (+0x8142) and
// vibration (+0x8140) flags and 0x40 halfwords of that game's save data
// (Save_MinigameData_800119F4) through the scratchpad, and copies them back afterwards.
// Callers: the in-game loop on exit reason 21 (index +0x8166, the arcade room
// 0x5B), the debug MINI GAME menu (mode 6), and mode 2 (always 1, boxing).
s32 Minigame_Run_80011A2C(s32 id) {
    Struct11A2C exe;
    u16 *buf;
    u16 *src;
    s16 i;

    src = Save_MinigameData_800119F4(id);
    buf = (u16 *)0x1F800000;
    buf[0] = 0;
    if (D_800EC410_game.stereo != 0) {
        buf[0] = 1;
    }
    if (D_800EC410_game.vibration != 0) {
        buf[0] |= 2;
    }
    for (i = 0; i < 0x40; i++) {
        buf[i + 1] = src[i];
    }
    Sound_SaveVolume_800865B4();
    Cd_LoadExe_80011C1C(D_800A85E8_minigameFiles[id], &exe);
    Game_ShutdownSystem_8005CEE0();
    exe.s_addr = (void *)0x801EFFF0;
    exe.s_size = 0;
    func_8002F230();
    func_8002F920(&exe, 1, 0);
    func_80028370(0);
    func_800284E4(0);
    Game_InitSystem_8005CD70();
    if (buf[0] & 1) {
        D_800EC410_game.stereo = 1;
    } else {
        D_800EC410_game.stereo = 0;
    }
    if (buf[0] & 2) {
        D_800EC410_game.vibration = 1;
    } else {
        D_800EC410_game.vibration = 0;
    }
    src = Save_MinigameData_800119F4(id);
    for (i = 0; i < 0x40; i++) {
        src[i] = buf[i + 1];
    }
    Sound_RestoreVolume_800865D4();
    Load_NowLoading_80011754();
    D_800EC410_game.gameMode = 3;
    return 0;
}
