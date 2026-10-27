// cardmenu.h: the memory card menu overlay (bns.00E000, src/overlays/memory_card): the functions its
// files share. Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef CARDMENU_H
#define CARDMENU_H

// src/overlays/memory_card/card_pocket_menu.c
extern s32 CardMenu_PocketRunMenu_8013F660(void);

// src/overlays/memory_card/card_name_entry.c
extern s32 CardMenu_OnRenameWrite_8013B420(void);
extern s32 CardMenu_ConfirmName_8013B49C(void);
extern s32 CardMenu_NameEntryInit_8013B570(void);
extern s32 CardMenu_NameEntryInput_8013B6E4(void);
extern s32 CardMenu_DrawNameEntry_8013BC84(void);

// src/overlays/memory_card/card_thread.c
extern s32 CardMenu_ThreadStop_80141AE4(void);
extern s32 CardMenu_ThreadReset_80141B20(void);
extern s32 CardMenu_ThreadRun_80141B30(void);

// src/overlays/memory_card/card_draw.c
extern s32 CardMenu_DrawMenuTitle_8013FB60(s32 menu);
extern s32 CardMenu_DrawActionList_8013FC5C(s32 sel, s16 *avail);
extern u8 *CardMenu_GetDefaultName_8013FD74(void);
extern s32 CardMenu_DrawNameEntryLabels_8013FD80(s16 *shown);
extern s32 CardMenu_PocketDrawButtonLabels_8013FED0(void);
extern s32 CardMenu_DrawChecking_8013FF2C(s32 fileScreen);
extern s32 CardMenu_DrawYesNo_8014001C(s32 sel);
extern s32 CardMenu_DrawButtonHelp_801400A4(s32 choosingSlot);
extern s32 CardMenu_DrawEmptySlot_80140124(s32 slot);
extern s32 CardMenu_DrawStateMessages_8014019C(void);

// src/overlays/memory_card/card_pocket.c
extern s32 CardMenu_RunPocketStation_8013C810(void);

// src/overlays/memory_card/card_menu.c
extern s32 CardMenu_TextWidth_80136120(u8 *str);
extern s32 CardMenu_DrawWindow_80136160(s32 x, s32 y, s32 w, s32 h);
extern s32 CardMenu_DrawDialogBox_80136554(s32 x, s32 y, s32 w, s32 h);
extern s32 CardMenu_SetState_8013784C(s32 state, s32 fileListMode);
extern s32 CardMenu_DrawIcon_80139484(s32 texture,s32 x,s32 y);
extern s32 CardMenu_DrawBackground_80139A80(void);
extern s32 CardMenu_YesNoInput_80139F20(void);
extern s32 CardMenu_ConfirmPressed_8013A418(void);
extern s32 CardMenu_UpdateFade_8013A64C(void);

// Globals other files use too (the data itself is still in the disassembly; data is not decompiled yet).
extern s16 D_8013AF78_fileListMode;
extern s16 D_8013AF7E_state;
extern s16 D_8013AF82_yesNoCursor;
extern s16 D_8013AF8E_fadeState;
extern s16 D_8013AF90_fadeLevel;
extern s32 D_8013F2B0_pocketScreen;

#endif // CARDMENU_H
