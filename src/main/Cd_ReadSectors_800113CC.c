#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Sub4;

typedef struct {
    Sub4 unk0;
    u32 unk4;
    u8 unk8[0x10];
} Struct10;

typedef struct {
    Sub4 unk0;
    void *unk4;
    u32 unk8;
} StructC2;

typedef struct {
    u32 unk00;
    u8 unk04[0x40];
    u8 unk44[0x2C];
    u8 unk70[0x10];
} StructE3950;

extern StructE3950 D_800E3950_cd;

extern void Cd_StopXA_8001231C(void);
extern void Cd_Flush_80012964(s32);
extern void Cd_FilePos_80012C0C(Struct10 *arg0, s32 arg1);
extern s32 func_80025D84(Struct10 *arg0);
extern void func_80025C80(s32 arg0, Struct10 *arg1);
extern void Cd_Queue_80012360(s32 arg0, void *arg1, void *arg2, s32 arg3);

s32 Cd_ReadSectors_800113CC(s32 file, s32 sector, u32 count, void *dst) {
    Struct10 pos;
    StructC2 req;

    if (D_800E3950_cd.unk00 & 0x10000) {
        Cd_StopXA_8001231C();
        Cd_Flush_80012964(0);
    }
    Cd_FilePos_80012C0C(&pos, file);
    func_80025C80(func_80025D84(&pos) + sector, &pos);
    req.unk0 = pos.unk0;
    req.unk4 = dst;
    req.unk8 = count;
    Cd_Queue_80012360(0xE, &D_800E3950_cd.unk70, &D_800E3950_cd.unk44, 0);
    Cd_Queue_80012360(2, &req, &D_800E3950_cd.unk44, 0);
    Cd_Queue_80012360(1, 0, &D_800E3950_cd.unk44, 0);
    Cd_Queue_80012360(0x20, &req, &D_800E3950_cd.unk44, 0);
    return 0;
}
