#include "ctx.h"
#include "cd.h"

typedef struct {
    char unk0[4];
} Name;

typedef struct {
    Name name;
    char unk4[20];
} Buf;

typedef struct {
    Name name;
    void *dest;                         // read destination (D_80136B70_checkSectors)
    s32 count;                          // sectors to read (2)
} Entry;

extern CdManager D_800E3950_cd;
extern void D_80136B70_checkSectors(void);

extern void Cd_StopXA_8001231C(void);
extern void Cd_Flush_80012964(s32);
extern void CdIntToPos(s32, void *);
extern void Cd_Queue_80012360(s32, void *, void *, s32);
extern void Cd_Sync_8001256C(s32);

s32 Boot_ReadCheckSectors_80136A50(void) {
    Buf buf;
    Entry entry;
    u8 *p;

    if (D_800E3950_cd.state & 0x10000) {
        Cd_StopXA_8001231C();
        Cd_Flush_80012964(0);
    }

    CdIntToPos(0x18, &buf);
    p = D_800E3950_cd.result;
    entry.name = buf.name;
    entry.dest = (void *)D_80136B70_checkSectors;
    entry.count = 2;
    Cd_Queue_80012360(0xE, &D_800E3950_cd.mode, p, 0);
    Cd_Queue_80012360(2, &entry, p, 0);
    Cd_Queue_80012360(1, 0, p, 0);
    Cd_Queue_80012360(0x20, &entry, p, 0);
    Cd_Sync_8001256C(0);
    return 0;
}
