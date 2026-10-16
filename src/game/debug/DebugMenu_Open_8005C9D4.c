#include "ctx.h"

typedef struct {
    s16 x;                              // window x
    s16 y;                              // window y
    void *items;                        // item array (0x24-byte rows, flags 0 ends)
} Struct8005C9D4;

extern void DebugMenu_AddWindow_8007D338(Struct8005C9D4 *arg0);
extern s32 D_800B00EC_debugMenuMain;
extern s32 D_800B0254_debugMenuPause;

// Opens the developer menu: D_800B00EC_debugMenuMain (KAKERU, MON xN, MON PRM,
// MON COL, ZAKO, SOUND, COLTEST, RESET) and a "PAUSE" window. Nothing calls it
// in the retail build. The item value pointers are 0 in the EXE but filled in at
// runtime; forcing a call in PCSX-Redux (control.py debug-menu) shows live
// values, e.g. Spike's GRAVT 173 and RUNSP 1010 at 0x800EC0D4 / 0x800EC0F4.
void DebugMenu_Open_8005C9D4(void) {
    Struct8005C9D4 win;

    win.x = 0x14;
    win.y = 0x46;
    win.items = &D_800B00EC_debugMenuMain;
    DebugMenu_AddWindow_8007D338(&win);
    win.x = 0x10E;
    win.y = 0xBE;
    win.items = &D_800B0254_debugMenuPause;
    DebugMenu_AddWindow_8007D338(&win);
}
