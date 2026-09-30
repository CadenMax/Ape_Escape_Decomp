#include "ctx.h"
#include "game.h"

typedef struct {
    s32 unk0;
    u32 unk4;
    u8 unk8[0x10];
} Struct10;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
} StructItem;

typedef struct {
    StructItem *unk0;
    s32 unk4;
} StructEntry;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    StructItem *unk1C;
    s32 unk20;
    s32 unk24;
    u8 pad28[0x1C];
    s32 unk44;
} Struct3950;

extern Struct3950 D_800E3950_cd;
extern StructEntry D_800A8290_rooms[];
extern Game D_800EC410_game;

extern s32 Load_StartsAtFirstFile_800115F4(s16, s16);
extern void Cd_FilePos_80012C0C(Struct10 *arg0, u16 arg1);
extern s32 func_80025D84(Struct10 *arg0);
extern void Cd_Queue_80012360(s32 arg0, void *arg1, void *arg2, s32 arg3);

s32 Load_SeekRoom_800114D8(s32 arg0) {
    Struct10 sp10;
    u8 sp28;
    StructItem *item;
    Game *c;
    Struct3950 *p;

    c = &D_800EC410_game;
    p = &D_800E3950_cd;
    item = D_800A8290_rooms[arg0].unk0;
    p->unk24 = arg0;
    p->unk1C = item;
    if (Load_StartsAtFirstFile_800115F4(c->room, (s16)arg0) != 0) {
        p->unk20 = 0;
        Cd_FilePos_80012C0C(&sp10, item->unk0);
    } else {
        p->unk20 = 1;
        Cd_FilePos_80012C0C(&sp10, item->unk8);
    }
    sp28 = 0x80;
    D_800E3950_cd.unk18 = func_80025D84(&sp10);
    Cd_Queue_80012360(0xE, &sp28, &D_800E3950_cd.unk44, 0);
    Cd_Queue_80012360(2, &sp10, &D_800E3950_cd.unk44, 0);
    Cd_Queue_80012360(1, 0, &D_800E3950_cd.unk44, 0);
    Cd_Queue_80012360(0x15, 0, &D_800E3950_cd.unk44, 0);
    Cd_Queue_80012360(1, 0, &D_800E3950_cd.unk44, 0);
    return 0;
}
