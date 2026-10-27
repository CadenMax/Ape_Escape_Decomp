// libcd.h: Sony's Psy-Q libcd types (the CD position, file record, ADPCM filter, attenuator, the STR sector header and
// the callback type) and its command, mode, status and interrupt constants, under the SDK's own names.
// The names, field names, layouts and values are copied from Psy-Q's LIBCD.H (~/ape-tools/psyq/v45/INCLUDE, the SDK
// release whose objects the game links; v40-v47 agree on every type here), so they are SDK evidence
// (docs/glossary.md). As in libgpu.h, only the member types are spelled with ctx.h's names: Sony's u_long / u_char /
// u_short are u32 / u8 / u16 here (same sizes and signedness), so the header needs nothing beyond ctx.h.
// The game's own CD structures (the command ring, the read requests, the HED file table) are in cd.h; MINI3's copy of
// the library's CdRead state is mini3_libcd.h.
// Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef LIBCD_H
#define LIBCD_H

// CD-ROM mode bits (the CdlSetmode parameter).
#define CdlModeStream 0x100     // normal streaming
#define CdlModeStream2 0x120    // sub-header information included
#define CdlModeSpeed 0x80       // 0: normal speed, 1: double speed
#define CdlModeRT 0x40          // 0: ADPCM off, 1: ADPCM on
#define CdlModeSize1 0x20       // 0: 2048 bytes, 1: 2340 bytes
#define CdlModeSize0 0x10       // 0: -, 1: 2328 bytes
#define CdlModeSF 0x08          // 0: channel off, 1: channel on
#define CdlModeRept 0x04        // 0: report off, 1: report on
#define CdlModeAP 0x02          // 0: autopause off, 1: autopause on
#define CdlModeDA 0x01          // 0: CD-DA off, 1: CD-DA on

// Status bits.
#define CdlStatPlay 0x80        // playing CD-DA
#define CdlStatSeek 0x40        // seeking
#define CdlStatRead 0x20        // reading data sectors
#define CdlStatShellOpen 0x10   // once shell open
#define CdlStatSeekError 0x04   // seek error detected
#define CdlStatStandby 0x02     // spindle motor rotating
#define CdlStatError 0x01       // command error detected

// CdGetDiskType results.
#define CdlStatNoDisk 0
#define CdlOtherFormat 1
#define CdlCdromFormat 2

// CD-ROM primitive commands (CdControl / CdControlB / CdControlF).
#define CdlNop 0x01
#define CdlSetloc 0x02
#define CdlPlay 0x03
#define CdlForward 0x04
#define CdlBackward 0x05
#define CdlReadN 0x06
#define CdlStandby 0x07
#define CdlStop 0x08
#define CdlPause 0x09
#define CdlMute 0x0b
#define CdlDemute 0x0c
#define CdlSetfilter 0x0d
#define CdlSetmode 0x0e
#define CdlGetparam 0x0f
#define CdlGetlocL 0x10
#define CdlGetlocP 0x11
#define CdlGetTN 0x13
#define CdlGetTD 0x14
#define CdlSeekL 0x15
#define CdlSeekP 0x16
#define CdlReadS 0x1B

// Interrupts (CdSync / CdReady results).
#define CdlNoIntr 0x00          // no interrupt
#define CdlDataReady 0x01       // data ready
#define CdlComplete 0x02        // command complete
#define CdlAcknowledge 0x03     // acknowledge (reserved)
#define CdlDataEnd 0x04         // end of data detected
#define CdlDiskError 0x05       // error detected

// BCD conversions.
#ifndef btoi
#define btoi(b) ((b) / 16 * 10 + (b) % 16) // BCD to u8
#endif
#ifndef itob
#define itob(i) ((i) / 10 * 16 + (i) % 10) // u8 to BCD
#endif

#define CdlMAXTOC 100

// A CdSyncCallback / CdReadyCallback callback: the interrupt and the result bytes.
typedef void (*CdlCB)(u8, u8 *);

// A CD position.
typedef struct {
    u8 minute;                          // 0x00 minute (BCD)
    u8 second;                          // 0x01 second (BCD)
    u8 sector;                          // 0x02 sector (BCD)
    u8 track;                           // 0x03 track (void)
} CdlLOC;

// An ADPCM filter (the CdlSetfilter parameter).
typedef struct {
    u8 file;                            // 0x00 file ID (always 1)
    u8 chan;                            // 0x01 channel ID
    u16 pad;                            // 0x02 Sony's libcd CdlFILTER layout
} CdlFILTER;

// An attenuator setting (CdMix).
typedef struct {
    u8 val0;                            // 0x00 volume for CD(L) -> SPU (L)
    u8 val1;                            // 0x01 volume for CD(L) -> SPU (R)
    u8 val2;                            // 0x02 volume for CD(R) -> SPU (L)
    u8 val3;                            // 0x03 volume for CD(R) -> SPU (R)
} CdlATV;

// Limits of the low-level file system for CdSearchFile.
#define CdlMAXFILE 64           // max number of files in a directory
#define CdlMAXDIR 128           // max number of total directories
#define CdlMAXLEVEL 8           // max levels of directories

// A file found on the CD (CdSearchFile).
typedef struct {
    CdlLOC pos;                         // 0x00 file location
    u32 size;                           // 0x04 file size
    char name[16];                      // 0x08 file name (body)
} CdlFILE;

// The header of a CD-ROM STR (movie stream) sector.
typedef struct {
    u16 id;                             // 0x00
    u16 type;                           // 0x02
    u16 secCount;                       // 0x04
    u16 nSectors;                       // 0x06
    u32 frameCount;                     // 0x08
    u32 frameSize;                      // 0x0C
    u16 width;                          // 0x10
    u16 height;                         // 0x12
    u32 dummy1;                         // 0x14
    u32 dummy2;                         // 0x18
    CdlLOC loc;                         // 0x1C
} StHEADER;

// Functions, with the prototypes of Psy-Q's LIBCD.H (~/ape-tools/psyq/v45/INCLUDE; MINI3 links Psy-Q 4.1, whose
// LIBCD.H declares them the same way), for the ones the game calls. Sony's long / u_long / u_short / u_char /
// short are spelled s32 / u32 / u16 / u8 / s16 (same sizes and signedness). A file whose shipped code calls
// one with another type declares it itself, and its prototype here is wrapped in #ifndef DECLARES_<name>
// (docs/naming.md, Code style).
void StSetRing(u32 *ring_addr, u32 ring_size);
void StUnSetRing(void);
void StSetStream(u32 mode, u32 start_frame, u32 end_frame, void (*func1)(), void (*func2)());
#ifndef DECLARES_StFreeRing
u32 StFreeRing(u32 *base);
#endif
#ifndef DECLARES_StGetNext
u32 StGetNext(u32 **addr, u32 **header);
#endif
void StRingStatus(s16 *free_sectors, s16 *over_sectors);
void StCdInterrupt(void);
int StGetBackloc(CdlLOC *loc);
#ifndef DECLARES_CdSearchFile
CdlFILE *CdSearchFile(CdlFILE *fp, char *name);
#endif
#ifndef DECLARES_CdIntToPos
CdlLOC *CdIntToPos(int i, CdlLOC *p);
#endif
#ifndef DECLARES_CdControl
int CdControl(u8 com, u8 *param, u8 *result);
#endif
#ifndef DECLARES_CdControlB
int CdControlB(u8 com, u8 *param, u8 *result);
#endif
#ifndef DECLARES_CdGetSector
int CdGetSector(void *madr, int size);
#endif
#ifndef DECLARES_CdPosToInt
int CdPosToInt(CdlLOC *p);
#endif
#ifndef DECLARES_CdRead
int CdRead(int sectors, u32 *buf, int mode);
#endif
int CdRead2(s32 mode);
int CdReadSync(int mode, u8 *result);
int CdReady(int mode, u8 *result);
int CdSetDebug(int level);
int CdSync(int mode, u8 *result);
#ifndef DECLARES_CdReadyCallback
CdlCB CdReadyCallback(CdlCB func);
#endif
int CdInit(void);
int CdLastCom(void);

#endif // LIBCD_H
