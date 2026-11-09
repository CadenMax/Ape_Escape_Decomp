#ifndef DEBUG_H
#define DEBUG_H

// The debug menu (src/game/debug/debug_menu.c) and the debug text printer (debug_text.c).

// A developer-menu item row (0x24 bytes). DebugMenu_BindValue_8007D240 and the other setters fill value..type
// at run time; a row whose flags is 0 ends its window. A 0x8003 row opens a sub-window: value holds its rows.
typedef struct DebugMenuItem {
    u16 flags;                  // 0x00
    s16 unk2;                   // 0x02
    u8 *name;                   // 0x04 the row's text
    void *value;                // 0x08 the bound variable, or a sub-window's rows
    s32 (*cb)(s32);             // 0x0C
    s32 min;                    // 0x10
    s32 max;                    // 0x14
    s32 initValue;              // 0x18 value read when the item was bound; R2 writes it back
    s32 step;                   // 0x1C
    u8 type;                    // 0x20 DEBUG_VALUE_* of the bound variable
} DebugMenuItem;

// src/game/debug/debug_menu.c
extern void DebugMenu_BindValue_8007D240(DebugMenuItem *item, void *addr, s32 type);
extern void DebugMenu_BindToggle_8007D29C(DebugMenuItem *item, void *addr, s32 type);
extern void DebugMenu_SetRange_8007D2F0(DebugMenuItem *item, s32 min, s32 max);
extern void DebugMenu_SetCallback_8007D2FC(DebugMenuItem *item, s32 (*cb)(s32));
extern void DebugMenu_SetStep_8007D304(DebugMenuItem *item, s32 step);
extern void DebugMenu_Reset_8007D150(void);
extern void DebugMenu_Run_8007D590(void);

// src/game/debug/debug_text.c
extern void DebugText_Printf_8008C7D0(s8 *fmt, ...);
extern void DebugText_PrintfForced_8008CCDC(u8 *fmt, ...);
extern void DebugText_Log_8008D144(s32 text, s32 value);
extern void DebugText_Reset_8008C470(void);
extern s32 DebugMinigameMenu_Main_8008D2D0(void);
extern void DebugText_SetPos_8008C4A0(s32 x, s32 y);
extern void DebugText_SetPosThunk_8008CD40(s32 x, s32 y);

// src/game/debug/debug_mon.c
extern void DebugMenu_SetupMonCount_80043080(void);
extern void DebugMenu_SetupMonParams_80043110(s32 idx);

// Globals other files use too. One defined in C is defined in the file that owns it; the rest live in the image's disassembly.
#ifndef DECLARES_D_800B00EC_debugMenuMain
extern DebugMenuItem D_800B00EC_debugMenuMain[10];
#endif
extern DebugMenuItem D_800AED00_monCountMenuItems[3];
extern DebugMenuItem D_800AED6C_monParamMenuItems[20];
extern DebugMenuItem D_800AF670_zakoMenuItems[17];
extern DebugMenuItem D_800AFC48_monColorItems[5];
extern DebugMenuItem D_800AFCFC_kakeruMenuItems[19];
extern DebugMenuItem D_800AFFA8_soundMenuItems[2];
extern DebugMenuItem D_800AFFF0_colTestMenuItems[7];

// The value editor's value types (DebugMenu_BindValue_8007D240 / BindToggle's type, DebugMenu_ReadValue /
// WriteValue): DebugMenu_ReadValue_8007D178 loads the value as s8, s16, s32 or u8 for 0-3 (debug_menu.c), and in the
// game ReadValue(0x800EC0D4, 2) returned the KAKERU "GRAVT" word 173 as the s32 (verified.tsv 8007D178, level game).
#define DEBUG_VALUE_S8 0
#define DEBUG_VALUE_S16 1
#define DEBUG_VALUE_S32 2
#define DEBUG_VALUE_U8 3

#endif // DEBUG_H
