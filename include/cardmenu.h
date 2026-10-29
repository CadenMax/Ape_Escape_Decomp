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

// Globals other files use too. One defined in C is defined in the file that owns it; the rest live in the image's disassembly.
extern s16 D_8013AF78_fileListMode;
extern s16 D_8013AF7E_state;
extern s16 D_8013AF82_yesNoCursor;
extern s16 D_8013AF8E_fadeState;
extern s16 D_8013AF90_fadeLevel;
extern s32 D_8013F2B0_pocketScreen;

// Memory card menu states: D_8013AF7E_state, CardMenu_SetState_8013784C and CardMenu_PocketSetState_8013CD3C.
// Each state selects its own message rows: CardMenu_DrawStateMessages_8014019C draws
// D_801404A0_messages[D_80141970_stateMessages[state]] (card_draw.c), so a state is named after the text it shows,
// decoded from the overlay (glyph byte + 0x31). Where two states share a message, or show none, the name is code-proof:
// it comes from the handler the state runs (names in experiments/runtime/verified.tsv, bns.00E000): CHECKING / FILE_SCREEN /
// NAME_ENTRY / POCKET_CHECKING / POCKET_TRANSFER_SCREEN / POCKET_LOAD_DONE draw a screen instead of a message;
// SAVE_CHECK / SAVE_WRITE / RENAME_WRITE all show "Saving..." and run CardMenu_OnSaveCheck / OnSaveWrite /
// OnRenameWrite; POCKET_NO_CARD and POCKET_NOT_POCKETSTATION show the same rows and differ by the PocketStation type
// check; the two "Download?" states are entered with no PKT file (_NEW) and with one (_EXISTING). States 3, 0xE, 0x16,
// 0x1B, 0x1C and 0x30 stay numbers (no message of their own and no handler that tells them apart).
#define CARDMENU_STATE_CHECKING 0x00            // "Checking... / Do not remove / MEMORY CARD" (CardMenu_DrawChecking)
#define CARDMENU_STATE_FILE_SCREEN 0x01         // the save-slot screen (CardMenu_DrawFileScreen)
#define CARDMENU_STATE_NO_CARD 0x02             // "No MEMORY CARD in MEMORY CARD slot 1"
#define CARDMENU_STATE_FORMAT_PROMPT 0x04       // "... is not Formatted / Format?"
#define CARDMENU_STATE_LOAD_CONFIRM 0x05        // "(name) Load"
#define CARDMENU_STATE_SAVE_CHECK 0x06          // "Saving..." (CardMenu_OnSaveCheck)
#define CARDMENU_STATE_DELETE_CONFIRM 0x07      // "(name) Delete"
#define CARDMENU_STATE_SAVE_WRITE 0x08          // "Saving..." (CardMenu_OnSaveWrite)
#define CARDMENU_STATE_CARD_FULL 0x09           // "MEMORY CARD is full / Insert a new MEMORY CARD or delete 1 block"
#define CARDMENU_STATE_FORMATTING 0x0A          // "Formatting..."
#define CARDMENU_STATE_COMPLETED 0x0B           // "Completed / Continue game?"
#define CARDMENU_STATE_DELETING 0x0C            // "Deleting..."
#define CARDMENU_STATE_OVERWRITE_CONFIRM 0x0D   // "(name) data will be overwritten"
#define CARDMENU_STATE_NAME_ENTRY 0x0F          // the name entry screen (CardMenu_DrawNameEntry)
#define CARDMENU_STATE_NAME_CONFIRM 0x10        // "Save this name?"
#define CARDMENU_STATE_RENAME_WRITE 0x11        // "Saving..." (CardMenu_OnRenameWrite)
#define CARDMENU_STATE_POCKET_NO_CARD 0x12      // "No PocketStation in slot 1"
#define CARDMENU_STATE_POCKET_CHECKING 0x13     // "... PocketStation" checking rows (CardMenu_PocketStartCheck)
#define CARDMENU_STATE_POCKET_APP_RUNNING 0x14  // "Stop PocketStation Game"
#define CARDMENU_STATE_POCKET_DOWNLOADING 0x15  // "Dwnloading... / Do not remove / PocketStation" (sic)
#define CARDMENU_STATE_POCKET_NO_SPACE 0x17     // "Not enough free blocks to save / Need 12 block"
#define CARDMENU_STATE_POCKET_FORMAT_PROMPT 0x18 // "PocketStation in slot 1 not Formatted / Format?"
#define CARDMENU_STATE_POCKET_FORMATTING 0x19   // "Formatting... / Do not remove / PocketStation"
#define CARDMENU_STATE_POCKET_OVERWRITE_CONFIRM 0x1A // "Overwrite?"
#define CARDMENU_STATE_POCKET_TRANSFER_SCREEN 0x1D // the transfer screen (CardMenu_PocketDrawTransferScreen)
#define CARDMENU_STATE_POCKET_NO_GAME_DATA 0x1E // "No PocketStation Game Data"
#define CARDMENU_STATE_POCKET_DOWNLOAD_MONKEY_CONFIRM 0x1F // "Dwonload Monkey?" (sic)
#define CARDMENU_STATE_POCKET_LOADING 0x20      // "Loading"
#define CARDMENU_STATE_POCKET_LOADING_WRITE 0x21 // "Loading / Do not remove / PocketStation", after Card_Request(CARD_OP_WRITE_PKT_HEAD)
#define CARDMENU_STATE_POCKET_LOAD_DONE 0x22    // the count animation after a finished load
#define CARDMENU_STATE_SAVE_PROMPT 0x23         // "Save game data onto the MEMORY CARD?"
#define CARDMENU_STATE_POCKET_NOT_POCKETSTATION 0x24 // the 0x12 rows, when the card in the slot is not a PocketStation
#define CARDMENU_STATE_POCKET_DOWNLOAD_CONFIRM_NEW 0x25 // "Download?" with no PKT file on the card
#define CARDMENU_STATE_POCKET_DOWNLOAD_DONE 0x26 // "Finished Download"
#define CARDMENU_STATE_POCKET_DOWNLOAD_CONFIRM_EXISTING 0x27 // "Download?" with a PKT file already there
#define CARDMENU_STATE_POCKET_UPLOAD_ITEM_CONFIRM 0x28 // "Upload Item?"
#define CARDMENU_STATE_BAD_CARD 0x29            // "Bad MEMORY CARD"
#define CARDMENU_STATE_FORMAT_FAILED 0x2A       // "Failed to format"
#define CARDMENU_STATE_SAVE_FAILED 0x2B         // "Failed to save"
#define CARDMENU_STATE_RENAME_FAILED 0x2C       // "Failed to Change name"
#define CARDMENU_STATE_DELETE_FAILED 0x2D       // "Failed to delete"
#define CARDMENU_STATE_POCKET_DOWNLOAD_FAILED 0x2E // "Download Failed"
#define CARDMENU_STATE_POCKET_UPLOAD_FAILED 0x2F // "Upload Failed"
#define CARDMENU_STATE_POCKET_NO_CHANGE_MONKEY 0x31 // "No Change Monkey"

#endif // CARDMENU_H
