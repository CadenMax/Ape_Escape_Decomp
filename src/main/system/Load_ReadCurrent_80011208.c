#include "ctx.h"
#include "cd.h"

typedef struct {
    u16 unk0;
    u16 unk2;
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
} Struct28;

extern CdManager D_800E3950_cd;
extern void Cd_FilePos_80012C0C(Struct10 *arg0, u16 arg1);
extern void Cd_Queue_80012360(s32 arg0, void *arg1, void *arg2, s32 arg3);

s32 Load_ReadCurrent_80011208(void) {
    Struct10 filePos;
    Struct28 req;

    Cd_FilePos_80012C0C(&filePos, D_800E3950_cd.list[D_800E3950_cd.listIdx].file);
    req.unk0 = filePos.unk0;
    req.unk4 = D_800E3950_cd.list[D_800E3950_cd.listIdx].dest;
    req.unk8 = filePos.unk4 >> 11;
    Cd_Queue_80012360(0xE, &D_800E3950_cd.mode, D_800E3950_cd.result, 0);
    Cd_Queue_80012360(2, &req, D_800E3950_cd.result, 0);
    Cd_Queue_80012360(1, (void *)0, D_800E3950_cd.result, 0);
    Cd_Queue_80012360(0x20, &req, D_800E3950_cd.result, 0);
    return 0;
}
