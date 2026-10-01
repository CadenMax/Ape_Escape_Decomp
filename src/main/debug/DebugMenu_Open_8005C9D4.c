#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    void *unk4;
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

    win.unk0 = 0x14;
    win.unk2 = 0x46;
    win.unk4 = &D_800B00EC_debugMenuMain;
    DebugMenu_AddWindow_8007D338(&win);
    win.unk0 = 0x10E;
    win.unk2 = 0xBE;
    win.unk4 = &D_800B0254_debugMenuPause;
    DebugMenu_AddWindow_8007D338(&win);
}
