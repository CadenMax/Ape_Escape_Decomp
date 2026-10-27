#ifndef DEBUG_H
#define DEBUG_H

// The debug menu (src/game/debug/debug_menu.c) and the debug text printer (debug_text.c).

// defined elsewhere; declared here for the prototypes below
struct Item;

// src/game/debug/debug_menu.c
extern void DebugMenu_BindValue_8007D240(struct Item *item, void *addr, s32 type);
extern void DebugMenu_BindToggle_8007D29C(struct Item *item, void *addr, s32 type);
extern void DebugMenu_SetRange_8007D2F0(struct Item *item, s32 min, s32 max);
extern void DebugMenu_SetCallback_8007D2FC(struct Item *item, s32 (*cb)(s32));
extern void DebugMenu_SetStep_8007D304(struct Item *item, s32 step);
extern void DebugMenu_Reset_8007D150(void);
extern void DebugMenu_Run_8007D590(void);

// src/game/debug/debug_text.c
extern void DebugText_Printf_8008C7D0(s8 *fmt, ...);
extern void DebugText_PrintfForced_8008CCDC(u8 *fmt, ...);
extern void DebugText_Log_8008D144(s32 text, s32 value);
extern void DebugText_Reset_8008C470(void);
extern void DebugText_SetPos_8008C4A0(s32 x, s32 y);
extern void DebugText_SetPosThunk_8008CD40(s32 x, s32 y);

// src/game/debug/debug_mon.c
extern void DebugMenu_SetupMonCount_80043080(void);
extern void DebugMenu_SetupMonParams_80043110(s32 idx);

// Globals other files use too (the data itself is still in the disassembly; data is not decompiled yet).
#ifndef DECLARES_D_800B00EC_debugMenuMain
extern s32 D_800B00EC_debugMenuMain;
#endif

#endif // DEBUG_H
