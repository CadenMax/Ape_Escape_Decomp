#ifndef CD_H
#define CD_H
#include "libcd.h"

// The CD manager and loader: the single block D_800E3950_cd (0x238 bytes).
// Cd_InitManager_800110B0 resets it, Cd_Queue_80012360 adds commands to the
// ring, Cd_Manage_800125B8 (once per frame) and Cd_Issue_80012A0C send them with
// CdControl, and Cd_ReadyCallback_800128C8 copies the sectors of a data read.
// The Load_* functions keep their file-list cursor in the same block.
// Several fields are also reached through absolute aliases, which stay as they are:
// D_800E3958_cdLoadPhase = loadPhase, D_800E3960_cdSeekSector = seekSector, D_800E3974_cdLoadRoom = room,
// D_800E3994_cdResult = result, D_800E39A4_cdLoadEnd = loadEnd.
// Evidence: docs/engine.md.

// One entry of a load list (D_800A7200_loadTables, D_800A8290_rooms[n].files):
// Load_Poll_800116C0 reads file `file` to `dest`, then hands it to
// Load_HandleFile_80011970(kind, dest). kind < 0 ends the list.
typedef struct LoadEntry {
    u16 file;               // 0x00 HED file id (Cd_FilePos_80012C0C)
    s16 kind;               // 0x02 0 raw, 1 TIM list, 2/3/4 sound banks 2/1/3; negative = end
    s32 dest;               // 0x04 load address
} LoadEntry;

// One command in the ring (Cd_Queue_80012360 fills it, Cd_Issue_80012A0C sends it).
typedef struct CdCommand {
    u8 com;                 // 0x00 CdControl command; 0x20 = CdlReadN serviced by Cd_ReadyCallback_800128C8
    s32 data[3];            // 0x04 copy of the parameter: CdlLOC, and for 0x20 also dest and sector count
    s32 result;             // 0x10 CdControl result buffer
    u8 *flag;               // 0x14 set to 0 when queued, 1 when issued (0x20: 1 when the read is done)
    s32 *param;             // 0x18 &data[0], or 0 when the command has no parameter
} CdCommand;

typedef struct CdManager {
    u32 state;              // 0x00 CD_STATE_*: 0 idle, 0x10000 XA streaming, 0x20000 seek, 0x40000 data read,
                            //      0x50000 commands pending, 0xE0000 / 0xF0000 retry
    s32 exitPending;        // 0x04 Game_UpdateExit_8005D8C0: -1 no exit pending, 0 transition started; only ever -1 or 0
                            //      (seen in game)
    s32 loadPhase;          // 0x08 CD_LOAD_PHASE_* (Game_UpdateExit transition 6; case 1 shares WAIT's code, but 1 is
                            //      never written) (alias D_800E3958_cdLoadPhase)
    s32 exitDest;           // 0x0C Game_UpdateExit: trigger zone (room << 8 | entrance) of transition 6
    s32 seekSector;         // 0x10 Load_RoomStartSector_80010D04 of the room last sought; -1 = none (alias D_800E3960_cdSeekSector)
    s32 exitZone;           // 0x14 Game_UpdateExit: trigger zone of the pending exit
    s32 seekPos;            // 0x18 CdPosToInt target of Load_SeekRoom_800114D8
    LoadEntry *list;        // 0x1C load list being read
    s32 listIdx;            // 0x20 entry being read (Load_Poll_800116C0 advances it)
    s32 room;               // 0x24 room whose list is loading, -1 for a table or caller list (alias D_800E3974_cdLoadRoom)
    s32 unk28;              // 0x28 cleared by Load_StartTable_80011104; nothing reads it
    s32 ticks;              // 0x2C Cd_Manage call count: it runs Cd_XAManage on every 5th; XAManage reads the status on every 10th
    s32 xaSector;           // 0x30 XA: current sector (CdlGetlocP), start sector at Cd_PlayXA_80011F6C
    s32 wait;               // 0x34 Cd_XAManage_80012110 calls (every 5th Cd_Manage tick) before it polls again (2 or 0x14 after a command)
    s32 modeTail;           // 0x38 ring tail when the last CdlSetmode was issued
    s32 issueTime;          // 0x3C VSync(-1) at the last issue; a read times out after 0x259
    u16 xaTrack;            // 0x40 XA track playing (D_800A8610_xaTracks index)
    u16 pad42;              // 0x42 no access in retail or the prototype
    u8 result[8];           // 0x44 CdControl result buffer (alias D_800E3994_cdResult)
    s32 readPtr;            // 0x4C where the next sector goes (+0x800 per sector)
    s32 readDst;            // 0x50 read destination, kept for a retry
    s32 loadEnd;            // 0x54 readPtr when the load list ended: the heap bump pointer (alias D_800E39A4_cdLoadEnd)
    u8 *readFlag;           // 0x58 set to 1 when the read is done
    s32 readCount;          // 0x5C sectors to read, kept for a retry
    s32 readLeft;           // 0x60 sectors left
    s32 lastCom;            // 0x64 last command issued
    s32 pos;                // 0x68 CdPosToInt of the head position; -1 while a seek is pending
    s32 setlocPos;          // 0x6C CdPosToInt of the last CdlSetloc
    u8 mode;                // 0x70 CdlSetmode parameter (0x80 = double speed)
    u8 pad71[3];            // 0x71 no access in retail or the prototype
    s16 tail;               // 0x74 ring: next command to issue
    s16 head;               // 0x76 ring: next free entry
    CdCommand q[16];        // 0x78 command ring
} CdManager;

extern void Cd_Sync_8001256C(s32);
extern void Cd_Manage_800125B8(void);
extern s32 Cd_StopXA_8001231C(void);
#ifndef DECLARES_Load_Poll_800116C0
extern s32 Load_Poll_800116C0(void);
#endif
extern s32 Load_StartTable_80011104(s32, s32);

// defined elsewhere; declared here for the prototypes below
struct RoomEntrance;

// src/game/core/cdload.c
#ifndef DECLARES_Game_ResetActors_80010B50
extern s32 Game_ResetActors_80010B50(s32 room);
#endif
extern s32 Room_GetEntrance_80010C3C(s32 room, s32 idx, struct RoomEntrance *dst);
extern s32 Room_Kind_80010CA4(s32 room);
extern s32 Room_Stage_80010CC0(s32 room);
#ifndef DECLARES_Load_RoomStartSector_80010D04
extern void Load_RoomStartSector_80010D04(s32 room);
#endif
extern s32 Load_StartList_80011194(LoadEntry *list);
extern s32 Cd_ReadSectors_800113CC(s32 file, s32 sector, u32 count, void *dst);
extern u16 *Save_MinigameData_800119F4(s32 idx);
extern s32 Cd_PlayXA_80011F6C(s32 track);
extern CdlFILE *Cd_FilePos_80012C0C(CdlFILE *pos, s32 file);
extern s32 Room_SetRoom46Files_80010CDC(s32 which);
extern s32 Room_CheckTriggerZones_80010D80(s32 mode);
extern s32 Cd_InitManager_800110B0(void);
extern s32 Load_ReadCurrent_80011208(void);
extern s32 Cd_ReadFile_800112E4(s32 file, s32 dst);
extern s32 Load_SeekRoom_800114D8(s32 room);
extern s32 Load_StartsAtFirstFile_800115F4(s16 from, s16 to);
extern s32 Load_NowLoading_80011754(void);
extern s32 Minigame_Run_80011A2C(s32 id);
extern s32 Cd_LoadFileTable_80011CF8(void);
extern s32 Cd_Queue_80012360(u8 cmd, void *args, void *result, u8 *flag);
extern void Cd_Flush_80012964(s32 mode);

// Globals other files use too. One defined in C is defined in the file that owns it; the rest live in the image's disassembly.
extern CdManager D_800E3950_cd;
extern u8 D_800E3994_cdResult[];

// Load_StartTable_80011104's first argument (cdload.c): 0 starts entry n of D_800A7200_loadTables, 1 starts room
// n's own load list (RoomDef.files). From the code: the two branches of Load_StartTable.
#define LOAD_FROM_TABLE 0
#define LOAD_FROM_ROOM 1

// The command ring's one command that is not Sony's (CdCommand.com, Cd_Queue_80012360's first argument; the others
// are LIBCD.H's Cdl* codes, which Cd_Issue_80012A0C hands to CdControl unchanged). From the code: Cd_Queue copies two
// more words for it and Cd_Issue turns it into CdControl(CdlReadN) plus the sector callback that reads data[2]
// sectors to data[1] (cdload.c).
#define CD_QUEUE_READ 0x20

// CdManager.state values whose meaning the code shows (Cd_Manage_800125B8 / Cd_Issue_80012A0C, cdload.c). From the
// code, and the two error states print cdload.c's own strings. XA_STREAM and PENDING were also seen in RAM in a boss
// room loaded from a saved scene (Spike freed and placed by RAM writes, a boss fight started by a direct call, cookies
// held at 5, the camera held, no input): XA_STREAM on the first 402 recorded VSyncs (from the third after the load)
// while the XA sector rose from 38627 to 39896 (39952 from PENDING's first row), PENDING for 6 VSyncs once the track
// had passed its length (Cd_XAManage_80012110's write), then IDLE; later PENDING for 6 VSyncs, READING for 17 and
// PENDING for 3 around a data read, then IDLE. XA_STREAM is written only after CdlReadS, and Cd_Manage runs Cd_XAManage
// on every 5th tick in it; PENDING is written when a read or the XA track ends, when a command is queued while IDLE, at
// init and in the stop and flush paths, and Cd_Manage's default case then issues the next queued command or goes IDLE
// (from the code). The `state & 0x10000` tests (stop XA and flush) also hold for PENDING and DISK_ERROR, so that bit
// stays a number.
#define CD_STATE_IDLE 0             // the queue is empty (after CdlComplete); Cd_Sync waits for it
#define CD_STATE_XA_STREAM 0x10000  // after CdlReadS: XA streaming
#define CD_STATE_SEEKING 0x20000    // after a CdlSeekL / CdlSeekP is issued; on completion pos = setlocPos
#define CD_STATE_READING 0x40000    // after CdlReadN and the ready callback
#define CD_STATE_READ_RETRY 0xE0000 // CdlDiskError or the 0x259-VSync timeout while reading; its case prints "CdManage: Read Retry"
#define CD_STATE_DISK_ERROR 0xF0000 // CdlDiskError otherwise, after the "CdManage: DiskError" string
#define CD_STATE_PENDING 0x50000    // a command ended or was queued: Cd_Manage issues the next or goes IDLE

// CdManager.loadPhase, seen in RAM through a door in Jungle River (room 0x09 to room 0x08): Spike placed inside the
// door's trigger zone by hand, cookies held at 5 by hand, no input. 1 is never written (from the code) and stays a
// number.
#define CD_LOAD_PHASE_WAIT 0 // every row of the door load but its last update (159 VSyncs: a circle wipe closed the
                             // view to black, still black at its end; seen in game), and every row outside the load;
                             // from the code Game_UpdateExit polls Load_Poll in it
#define CD_LOAD_PHASE_DONE 2 // 2 VSyncs (one update), the last rows before the new room (seen in RAM); from the code
                             // set when Load_Poll returns below 0, and the next update enters the room and sets it back
                             // to 0

#endif
