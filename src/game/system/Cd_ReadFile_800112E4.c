#include "ctx.h"
#include "cd.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
} Sub4;

typedef struct {
    Sub4 pos;                           // CdlLOC
    u32 size;                           // file size in bytes
    u8 unk8[0x10];
} Struct10;

typedef struct {
    Sub4 pos;                           // CdlLOC, the CdlSetloc parameter
    s32 dest;                           // read destination
    u32 sectors;                        // sectors to read
} StructC2;

extern CdManager D_800E3950_cd;

extern void Cd_StopXA_8001231C(void);
extern void Cd_Flush_80012964(s32);
extern void Cd_FilePos_80012C0C(Struct10 *arg0, s32 arg1);
extern void Cd_Queue_80012360(s32 arg0, void *arg1, void *arg2, s32 arg3);

// Queues a CD read of file `file` (an index into the KKIIDDZZ.HED sector
// table built by Cd_LoadFileTable_80011CF8) to address `dst`. Returns immediately;
// callers wait with Cd_Sync_8001256C(0) or poll for the idle state (Load_Poll_800116C0).
s32 Cd_ReadFile_800112E4(s32 file, s32 dst) {
    Struct10 pos;
    StructC2 req;

    if (D_800E3950_cd.state & 0x10000) {
        Cd_StopXA_8001231C();
        Cd_Flush_80012964(0);
    }

    Cd_FilePos_80012C0C(&pos, file);
    req.pos = pos.pos;
    req.dest = dst;
    req.sectors = pos.size >> 11;
    Cd_Queue_80012360(0xE, &D_800E3950_cd.mode, D_800E3950_cd.result, 0);
    Cd_Queue_80012360(2, &req, D_800E3950_cd.result, 0);
    Cd_Queue_80012360(1, 0, D_800E3950_cd.result, 0);
    Cd_Queue_80012360(0x20, &req, D_800E3950_cd.result, 0);
    return 0;
}
