#include "ctx.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
} Sub4;

typedef struct {
    Sub4 unk0;
    u32 unk4;
    u8 unk8[0x10];
} Struct10;

typedef struct {
    Sub4 unk0;
    s32 unk4;
    u32 unk8;
} StructC2;

typedef struct {
    s32 unk00;
    u8 unk04[0x18];
    void *unk1C;
    s32 unk20;
    s32 unk24;
    u8 unk28[0x1C];
    u8 unk44[0x2C];
    u8 unk70[0x10];
} StructGlobal;

extern StructGlobal D_800E3950_cd;

extern void Cd_StopXA_8001231C(void);
extern void Cd_Flush_80012964(s32);
extern void Cd_FilePos_80012C0C(Struct10 *arg0, s32 arg1);
extern void Cd_Queue_80012360(s32 arg0, void *arg1, void *arg2, s32 arg3);

// Queues a CD read of file `file` (an index into the KKIIDDZZ.HED sector
// table built by Cd_LoadFileTable_80011CF8) to address `dst`. Returns immediately;
// callers wait with Cd_Sync_8001256C(0).
s32 Cd_ReadFile_800112E4(s32 file, s32 dst) {
    Struct10 pos;
    StructC2 req;

    if (D_800E3950_cd.unk00 & 0x10000) {
        Cd_StopXA_8001231C();
        Cd_Flush_80012964(0);
    }
    Cd_FilePos_80012C0C(&pos, file);
    req.unk0 = pos.unk0;
    req.unk4 = dst;
    req.unk8 = pos.unk4 >> 11;
    Cd_Queue_80012360(0xE, &D_800E3950_cd.unk70, &D_800E3950_cd.unk44, 0);
    Cd_Queue_80012360(2, &req, &D_800E3950_cd.unk44, 0);
    Cd_Queue_80012360(1, 0, &D_800E3950_cd.unk44, 0);
    Cd_Queue_80012360(0x20, &req, &D_800E3950_cd.unk44, 0);
    return 0;
}
