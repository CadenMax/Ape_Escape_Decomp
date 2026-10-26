#include "ctx.h"
#include "banana.h"

// The objects, as main sees them: only their sizes (the frame layout) and the pad-1 held bits.
typedef struct Pad {
    u8 pad0[0x64];
    u16 held;                           // pad 1 buttons held (Banana_PadUpdate_801018A8)
    u8 pad66[0x78 - 0x66];
} Pad;

typedef struct Game {
    u8 pad0[0x85F4];
} Game;

extern void Gcc_main_80107628(void);
extern void ResetCallback(void);
extern void InitGeom(void);
extern s32 CdInit_8010DD20(void);
extern s32 CdSetDebug_8010DEF8(s32 level);
extern Pad *Banana_PadCreate_80101450(Pad *);
extern BananaDisp *Banana_DispCreate_80100FA4(BananaDisp *);
extern Game *Banana_GameCreate_80105014(Game *);
extern void Banana_PadInit_80101514(Pad *, s32, s32);
extern void Banana_DispInit_801010C0(BananaDisp *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void Banana_DispSetClearBg_80101294(BananaDisp *, s32);
extern void Banana_GameInit_80105184(Game *);
extern void Banana_LoadDebugFont_80100F40(void);
extern void Banana_PadUpdate_801018A8(Pad *);
extern void Banana_GameUpdate_8010527C(Game *, Pad *, BananaDisp *);
extern void Banana_DispFlip_80101368(BananaDisp *);
extern s32 VSync(s32);
extern void srand(u32);
extern void Banana_GameDestroy_801050A4(Game *, s32);
extern void Banana_DispDestroy_80101060(BananaDisp *, s32);
extern void Banana_PadDestroy_801014C0(Pad *, s32);
extern void StopRCnt(u32);
extern void StopCallback(void);

// main(): Crt0_Start_801075F4 jumps here, and like any GCC main it first calls __main (Gcc_main_80107628). The three
// game objects are locals of this frame (pad at sp+0x30, display at sp+0xA8, the 0x85F4-byte game at sp+0x218). It
// runs the frame loop until pad 1 holds START or SELECT (0x900), then destroys the objects (flag 2), stops the four
// root counters and the callbacks (docs/banana.md). The disassembly carried it as data words until 2026-10-24
// (docs/hidden-code.md).
s32 Banana_Main_80100DB8(void) {
    Pad pad;
    BananaDisp disp;
    Game game;

    Gcc_main_80107628();
    ResetCallback();
    InitGeom();
    CdInit_8010DD20();
    CdSetDebug_8010DEF8(0);
    Banana_PadCreate_80101450(&pad);
    Banana_DispCreate_80100FA4(&disp);
    Banana_GameCreate_80105014(&game);
    Banana_PadInit_80101514(&pad, 1, 1);
    Banana_DispInit_801010C0(&disp, 0x180, 0x100, 0x2C0, 0x100, 0x140, 0xF0, 1, 0, 0, 0);
    Banana_DispSetClearBg_80101294(&disp, 0);
    Banana_GameInit_80105184(&game);
    Banana_LoadDebugFont_80100F40();

    do {
        Banana_PadUpdate_801018A8(&pad);
        Banana_GameUpdate_8010527C(&game, &pad, &disp);
        Banana_DispFlip_80101368(&disp);
        srand(VSync(-1));
    } while (!(pad.held & 0x900));

    Banana_GameDestroy_801050A4(&game, 2);
    Banana_DispDestroy_80101060(&disp, 2);
    Banana_PadDestroy_801014C0(&pad, 2);
    StopRCnt(0xF2000000);
    StopRCnt(0xF2000001);
    StopRCnt(0xF2000002);
    StopRCnt(0xF2000003);
    StopCallback();
    return 0;
}
