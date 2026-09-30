#include "ctx.h"

typedef struct {
    char unk0[4];
} Name;

typedef struct {
    Name name;
    char unk4[20];
} Buf;

typedef struct {
    Name name;
    void *unk4;
    s32 unk8;
} Entry;

extern u32 D_800E3950_cd[];
extern void D_80136B70_keySectors(void);

extern void Cd_StopXA_8001231C(void);
extern void Cd_Flush_80012964(s32);
extern void func_80025C80(s32, void *);
extern void Cd_Queue_80012360(s32, void *, void *, s32);
extern void Cd_Sync_8001256C(s32);

s32 Boot_ReadKeySectors_80136A50(void) {
    Buf buf;
    Entry entry;
    u32 *p;

    if (D_800E3950_cd[0] & 0x10000) {
        Cd_StopXA_8001231C();
        Cd_Flush_80012964(0);
    }
    func_80025C80(0x18, &buf);
    p = &D_800E3950_cd[0x11];
    entry.name = buf.name;
    entry.unk4 = (void *)D_80136B70_keySectors;
    entry.unk8 = 2;
    Cd_Queue_80012360(0xE, &D_800E3950_cd[0x1C], p, 0);
    Cd_Queue_80012360(2, &entry, p, 0);
    Cd_Queue_80012360(1, 0, p, 0);
    Cd_Queue_80012360(0x20, &entry, p, 0);
    Cd_Sync_8001256C(0);
    return 0;
}
