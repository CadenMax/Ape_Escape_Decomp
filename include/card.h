#ifndef CARD_H
#define CARD_H

#include "libmcrd.h"

// The memory-card SYS file buffer D_800E1940_cardFile: one 0x2000-byte card block,
// read and written whole by Card_Request_80010000 (ops 1, 2, 5). It holds the standard
// PS1 file header (Card_BuildHeader_8001088C) and four save slots. Each slot is a copy
// of the save record D_800E00D8_save: Save_Load_80095F60 copies slot D_800E3946_cardSlot
// into it and Card_StoreSave_8001078C copies it back. The PKT file (op 12, 0x180 bytes)
// is read into the same buffer. An absolute alias stays as it is:
// D_800E1A40_cardFileIconFrame2 = hdr.icon[1]. Evidence: docs/memory-card.md, docs/engine.md.

typedef struct CardClut {
    s32 d[8];               // 16 BGR555 colours
} CardClut;

typedef struct CardIcon {
    s32 d[32];              // one 16x16 4-bit icon frame
} CardIcon;

// The 0x180-byte file header (the PS1 BIOS format).
typedef struct CardHeader {
    u8 magic[2];            // 0x00 'S' 'C'
    u8 iconFlag;            // 0x02 0x11 = one icon frame
    u8 blocks;              // 0x03 blocks used (1; 3 in Card_BuildKidzHeader_80010A10)
    u8 title[0x40];         // 0x04 SJIS title (D_800A39D8_cardTitle, "Ape Escape")
    u8 reserved44[12];      // 0x44 zeroed
    u16 mcIconCount;        // 0x50 PocketStation MC icon count (1)
    u8 pocketId[4];         // 0x52 PocketStation id "CRD0": in the memory-card file header format "CRD0" marks a save with no
                            //      PocketStation application ("MCX0"/"MCX1" mark one); the 86% save holds it
    u8 apIconCount[2];      // 0x56 PocketStation AP icon count (0)
    s32 reserved58;         // 0x58 zeroed (Card_BuildHeader_8001088C); inside Sony's reserve[28] (0x44-0x5F, "don't use"), Psy-Q sample CARDCONF/CARD.H
    s32 reserved5C;         // 0x5C zeroed; same reserved area
    CardClut clut;          // 0x60 icon CLUT (D_800A6B90_cardIconClut)
    CardIcon icon[2];       // 0x80 icon frames (D_800A6BB0_cardIconFrame1, D_800A6C30_cardIconFrame2)
} CardHeader;

// One save slot: the layout of the save record D_800E00D8_save (0x7A0 bytes).
typedef struct CardSlot {
    s16 room;               // 0x000 first room of the saved level (Save_Commit_80095C1C, Stage_FirstRoom_8009772C); negative = empty slot;
                            //       Save_Load_80095F60 does not read it
    u16 livesChipsPacked;       // 0x002 low byte Game.lives, high byte Game.energyChips (Save_PackHeader_80095E24, split by Save_Load_80095F60);
                                //       86% save: 0x3139 = 57 lives, 49 chips, as loaded (runtime evidence/exp-card-packed-words.json.gz)
    s32 gadgetsOwned;       // 0x004 Gadgets.owned
    s32 gadgetButtons;      // 0x008 Gadgets.buttons (4 bytes)
    u32 heldGadgetAmmoPacked;     // 0x00C held gadget << 16 | slingAmmoFlash << 8 | slingAmmoGuided; 86% save: 0x030406 = Slingshot held,
                                //       4 flash, 6 guided, as loaded (same evidence)
    s32 slingMaxPacked;         // 0x010 Game.slingFlashMax << 8 | Game.slingGuidedMax
    u32 options;            // 0x014 bit 0 stereo, bit 1 vibration, bits 16-23 / 24-31 the two volumes
    u8 name[0x10];          // 0x018 slot name ("File1" ... by default)
    u8 stageStatus[0x20];   // 0x028 D_800DFD30_stageStatus (+0x40 = level 0x18)
    u8 monkeysCaught[0x20]; // 0x048 D_800DFD58_stageMonkeysCaught
    u16 coinTable[0x80];    // 0x068 D_800DFC30_coinTable
    s32 minigameData[0x63];     // 0x168 mini-game save data, 0x84 bytes per mini-game id (Save_MinigameData_800119F4; Minigame_Run_80011A2C passes 0x40 halfwords to the game); room for three
    u8 roomMonkeyStates[0x2F0]; // 0x2F4 D_800DF8E0_roomMonkeyStates
    s32 flags[0x20];        // 0x5E4 D_800DFD80_saveFlags
    s32 trainingDone;       // 0x664 D_800DFE8C_trainingDone
    s32 raceFlags;          // 0x668 D_800DFE90_raceFlags; 86% save 0x1919: the code's bits for rooms 0x13 and 0x24, and the level select titles
                                //       room 0x13 "Buzz Attack Part 1" and room 0x24 "Buzz Attack Part 2" (the races; evidence/exp-card-packed-words.json.gz, exp-levelselect-row-titles.json.gz)
    s32 progressBytes[8];   // 0x66C D_800DFE98_progressBytes
    s32 briefedEras;        // 0x68C D_800DFEB8_briefedEras
    s32 bestTimes[0x20];    // 0x690 D_800DFE00_bestTimes
    u16 gameOvers;          // 0x710 Game.gameOvers
    u16 pad712;             // 0x712 the top half of the gameOvers word: Save_NewGame_80095A40 and Save_Commit_80095C1C
                            //      store CardSlotGameOverWord.gameOvers with sw, clearing it
    u32 stageCursor;        // 0x714 selEra << 16 | selStage (alias D_800E07EC_saveStageCursor)
    s32 seenCutscenes;      // 0x718 D_800DFEBC_seenCutscenes
    u8 pad71C[0x78];        // 0x71C saved and loaded with the rest of the slot (Card_StoreSave_8001078C copies the
                            //      whole CardSlot into the card file); no code reads or writes it by name, in retail or
                            //      the 1999 prototype
    s32 unk794;             // 0x794 cleared by Save_NewGame_80095A40
    u8 pad798[8];           // 0x798 saved and loaded with the rest of the slot (Card_StoreSave_8001078C copies the
                            //      whole CardSlot into the card file); no code reads or writes it by name, in retail or
                            //      the 1999 prototype
} CardSlot;

// The word at CardSlot+0x710 (gameOvers + pad712) seen as one s32. Save_NewGame_80095A40
// and Save_Commit_80095C1C store gameOvers with sw (clearing pad712), Save_Load_80095F60
// reads it back with lhu. Save_NewGame only matches through a struct member here, not a cast.
typedef struct CardSlotGameOverWord {
    u8 pad0[0x710];         // 0x00 CardSlot 0x000-0x70F (this view only reaches gameOvers)
    s32 gameOvers;          // 0x710 CardSlot.gameOvers as a word
} CardSlotGameOverWord;

typedef struct CardFile {
    CardHeader hdr;         // 0x0000
    CardSlot slot[4];       // 0x0180
} CardFile;

// The card request state D_800E3940_card (0x10 bytes; D_800E3950_cd follows). Card_Request_80010000
// sets `op` and `status` = 1, Card_Callback_800104E0 turns the libmcrd result into `status`, and
// Card_Retry_800106C4 counts `retries`. The memory card overlay (bns.00E000) polls `status` every frame.
// Absolute aliases stay as they are: D_800E3944_cardOp = op, D_800E3946_cardSlot = slot,
// D_800E3948_cardRetries = retries, D_800E394C_cardPocketImage = pktData. Evidence: docs/memory-card.md.
typedef struct CardState {
    s16 status;             // 0x00 1 busy, 0 done; -1 retries exhausted, -2 failed, -4 full, -5 no file, -6 file exists (create), -7 no card, -8 unformatted
    u16 pad02;              // 0x02 no access in retail or the 1999 prototype
    s16 op;                 // 0x04 last op passed to Card_Request_80010000 (0 accept, 1 read SYS, 4 exist, 5 create, 13 write PKT, ...)
    s16 slot;               // 0x06 selected save slot (0-3)
    s16 retries;            // 0x08 Card_Retry_800106C4 gives up (status -1) after 6
    void *pktData;          // 0x0C PocketStation file data written by ops 13/14/15 (0x80158000, set by CardMenu_PocketStartCheck_8013D1BC)
} CardState;

extern CardState D_800E3940_card;
#ifndef DECLARES_Card_Request_80010000
extern s32 Card_Request_80010000(s32, s32);
#endif

// defined elsewhere; declared here for the prototypes below
struct CardSlotScore;
struct StageInfo;
struct StageMonkeyStates;

// src/game/save/card.c
extern s32 Card_StoreSave_8001078C(CardSlot *slot);
extern void Card_Shutdown_80010B1C(void);
extern void Card_Init_80010AF0(void);

// src/game/save/save.c
extern void **Save_GetCoinTable_800963C8(void);
#ifndef DECLARES_Save_ProgressByte_8009648C
extern u32 Save_ProgressByte_8009648C(u32 idx);
#endif
// A progress byte at 5: the boss or story step is finished (backlog item 39, verify/2026-10-09-ingame-tests-round4: beating the boss (the knight forced to die) sets byte 1 2 -> 5 and the boss stays asleep; in the 86.3% save bytes 0-8 and 10-13 read 5 and byte 9 reads 0, verify/2026-11-10-constants-round18/P0-progress-bytes.json).
#define SAVE_PROGRESS_DONE 5
#ifndef DECLARES_Room_EntryShowsHud_80097700
extern s16 Room_EntryShowsHud_80097700(void);
#endif
extern s32 Stage_GetInfo_80097DEC(u32 idx, struct StageInfo *out);
extern void *TimeAttack_RankTimes_80097F40(unsigned int index);
extern struct StageMonkeyStates *Room_MonkeyStates_80097F68(s32 room, s32 *out);
#ifndef DECLARES_Save_CurrentScore_80098168
extern void Save_CurrentScore_80098168(void);
#endif
extern s32 Save_CompletionScore_8009824C(struct CardSlotScore *save);
extern s32 Save_NewGame_80095A40(void);
extern s32 Save_Commit_80095C1C(void);
extern s32 Save_StoreFlags_80095DCC(void);
extern s32 Save_PackHeader_80095E24(void);
extern s32 Save_StoreStageCursor_80095F2C(void);
extern s32 Save_Load_80095F60(void);
extern s32 Save_UpdateBestTime_800962B0(void);
extern CardSlot *Save_GetBlock_8009636C(void);
extern void *Save_GetRoomMonkeyStates_80096384(void);
extern s32 Save_TotalMonkeysCaught_80096390(u8 *counts);
extern s32 Save_SetFlag_800963D4(s32 flag);
extern u32 Save_SetProgressByte_80096440(u32 idx, u32 value);
extern s32 Save_SetRaceResult_800964BC(s32 room, s32 result);
extern s32 Save_RaceFlags_80096590(s32 room);
extern s32 Save_SetEraBriefed_800965BC(s32 index);
extern s32 Save_MarkCutsceneSeen_80096620(s32 n);
extern s32 Save_CutsceneSeen_80096648(s32 n);
extern s32 Save_StageStatus_80096660(s32 level);
extern s32 Save_StoreStageStatus_80096718(s32 level);
extern s32 Stage_EnterRoom_80096794(s32 room);
extern s32 Stage_StoreProgress_80096EEC(void);
extern s32 Room_StoreStateOnExit_8009708C(s32 next);
extern s32 Room_RestoreStateOnEnter_800973C0(s32 room);
extern s32 Monkey_RoomCaughtCheck_80097534(s32 *outCount);
extern s32 Stage_CountCaughtMonkeys_800975E4(void);
extern s32 Stage_FirstRoom_8009772C(s32 idx);
extern s32 Stage_IsTimed_80097758(void);
extern s32 LevelSelect_EntryKind_80097798(s32 room, s32 padRepeat);
extern s32 Training_Complete_80097900(void);
extern int Training_IsDone_800979C0(int n);
extern s32 Training_ExitRoom_800979DC(void);
extern s32 Stage_CaptureGoalMet_80097B40(void);
extern s32 Stage_UpdateClearStatus_80097CDC(void);
extern s32 func_8009800C(void);
extern s32 Save_StageCoins_80098090(s32 level);
extern int Collision_ReturnZero_80098400(void);

// src/overlays/memory_card/card_draw.c
extern u8 *CardMenu_GetMonkeyBookText_8013FC50(void);
extern int CardMenu_PocketDrawMenu_8013FE14(int selected, short *enabled);

// src/overlays/memory_card/card_menu.c
extern void CardMenu_DrawText_80136000(u8 *str, s32 x, s32 y, s32 clutY);
extern s32 CardMenu_DrawMainWindow_80139A54(s32 unused);

// src/overlays/memory_card/card_thread.c
extern s32 CardMenu_ThreadStart_80141A40(s32 entry);
extern s32 CardMenu_ThreadVSync_80141B64(void);

// src/game/unsorted/func_8009640C.c
extern s32 Save_GetFlag_8009640C(s32 arg0);

// src/game/save/save_coin.c
extern void Save_ClearCoins_80084990(void);
extern s32 Save_RoomCoinTaken_800849D4(s32 room);
extern void Save_AddRoomCoin_80084A34(u16 room);
extern int Save_CountCoins_80084AD4(void);

// Globals other files use too. One defined in C is defined in the file that owns it; the rest live in the image's disassembly.
extern CardFile D_800E1940_cardFile;
extern s16 D_800E3944_cardOp;
extern s16 D_800E3946_cardSlot;

// Card_Request_80010000's request codes (CardState.op, D_800E3944_cardOp). Code-proof: each is one case of
// Card_Request that issues one Sony libmcrd call (card.c; verified.tsv 80010000), and Card_Callback_800104E0 chains
// the accept / exist / read requests on a new card (to READ_SYS, READ_PKT, ACCEPT_SYS, ACCEPT_PKT or ACCEPT). SYS is the save
// file "BESCES-01564SYS", PKT the PocketStation file "BESCES-01564PKT".
#define CARD_OP_ACCEPT_SYS 0x00     // MemCardAccept; on a new card the callback reads SYS (CARD_OP_READ_SYS)
#define CARD_OP_READ_SYS 0x01       // MemCardReadFile SYS, 0x2000 bytes
#define CARD_OP_WRITE_SYS 0x02      // MemCardWriteFile SYS, 0x2000 bytes
#define CARD_OP_FORMAT 0x03         // MemCardFormat
#define CARD_OP_EXIST_SYS 0x04      // MemCardExist; on a new card -> CARD_OP_ACCEPT_SYS
#define CARD_OP_CREATE_SYS 0x05     // MemCardCreateFile SYS (1 block), then the 0x100-byte header
#define CARD_OP_NONE 0x06           // an empty case
#define CARD_OP_CLEAR_SLOTS 0x07    // Card_ClearSlots_80010720
#define CARD_OP_SET_CALLBACK 0x08   // MemCardCallback(Card_Callback_800104E0)
#define CARD_OP_CLEAR_CALLBACK 0x09 // MemCardCallback(0)
#define CARD_OP_ACCEPT_PKT 0x0A     // MemCardAccept; on a new card -> CARD_OP_READ_PKT
#define CARD_OP_EXIST_PKT 0x0B      // MemCardExist; on a new card -> CARD_OP_ACCEPT_PKT
#define CARD_OP_READ_PKT 0x0C       // MemCardReadFile PKT, 0x180 bytes
#define CARD_OP_CREATE_PKT 0x0D     // MemCardCreateFile PKT (12 blocks), then 0x18000 bytes
#define CARD_OP_WRITE_PKT 0x0E      // MemCardWriteFile PKT, 0x18000 bytes
#define CARD_OP_WRITE_PKT_HEAD 0x0F // MemCardWriteFile PKT, its first 0x180 bytes
#define CARD_OP_EXIST 0x10          // MemCardExist; on a new card -> CARD_OP_ACCEPT
#define CARD_OP_ACCEPT 0x11         // MemCardAccept; on a new card, status 0 and no read

// CardState.status, code-proof: 1 is stored with every request, and every other value is set from one Sony McErr* result
// (include/libmcrd.h) in Card_Request / Card_Callback, or by Card_Retry_800106C4 after 6 tries (card.c). -2 is
// compared but never stored, so it stays a number.
#define CARD_STATUS_BUSY 1
#define CARD_STATUS_OK 0            // McErrNone
#define CARD_STATUS_FAILED -1       // Card_Retry_800106C4: retries exhausted
#define CARD_STATUS_FULL -4         // McErrBlockFull
#define CARD_STATUS_NO_FILE -5      // McErrFileNotExist
#define CARD_STATUS_FILE_EXISTS -6  // McErrAlreadyExist
#define CARD_STATUS_NO_CARD -7      // McErrCardNotExist
#define CARD_STATUS_UNFORMATTED -8  // McErrNotFormat

// One race's byte of the Buzz Attack race flags: Save_RaceFlags_80096590(room)'s result (room ROOM_DIMA1 is the low
// byte of D_800DFE90_raceFlags, ROOM_DIMB1 the high byte). In-game (verified.tsv 800964BC / 80096590, level game):
// a lost race leaves 0x01 ("Buzz wins!"), the first win leaves 0x19 and pays the 5 coins ("Spike wins!", coins 10 ->
// 15). Save_SetRaceResult_800964BC sets FIRST_WIN only on the win that pays the coins and clears it on the next run.
#define RACE_FLAG_RAN 0x01
#define RACE_FLAG_FIRST_WIN 0x08
#define RACE_FLAG_WON 0x10

#endif
