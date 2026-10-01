#include "ctx.h"
#include "game.h"
#include "roommodel.h"

typedef struct Rec {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 padA;
} Rec;

typedef struct Item {
    u8 pad0[0x18];
    u32 *unk18;
    u8 pad1C[0x5C - 0x1C];
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x70 - 0x66];
    s16 unk70;
    s16 unk72;
    u32 *unk74;
    u8 pad78[0x88 - 0x78];
} Item;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern Item D_8013B730_models[];

extern void Ground_SetData_800433A0(s32);
extern RoomModel *Mem_Smalloc_8008C17C(s32);
extern void RoomModel_Bind_80015C54(RoomModel *, u32 *);
extern void Model_Bind_80015AE0(Item *, u32 *);

s32 Briefing_LoadModels_80138138(s32 n) {
    u32 *base = (u32 *)0x80154000;
    u32 *q;
    s32 i;
    RoomModel *nd;
    RoomModel *arr;

    D_800EC410_game.modelTable = base + (u16)base[11];
    D_800EC410_game.modelPlacements = base + (u16)base[12] + 1;
    D_800EC410_game.modelCount = *(base + (u16)base[12]);
    Ground_SetData_800433A0(0);
    D_800B4E24_roomModels = arr = Mem_Smalloc_8008C17C((D_800EC410_game.modelCount + 1) << 5);
    for (i = 0; i < D_800EC410_game.modelCount; i++) {
        D_800B4E24_roomModels[i].posX = ((Rec *)D_800EC410_game.modelPlacements)[i].unk4;
        D_800B4E24_roomModels[i].posZ = ((Rec *)D_800EC410_game.modelPlacements)[i].unk8;
        D_800B4E24_roomModels[i].posY = ((Rec *)D_800EC410_game.modelPlacements)[i].unk6;
        D_800B4E24_roomModels[i].areaMask = 0;
        RoomModel_Bind_80015C54(&D_800B4E24_roomModels[i], (u32 *)D_800EC410_game.modelTable + (u16)((u32 *)D_800EC410_game.modelTable)[((Rec *)D_800EC410_game.modelPlacements)[i].unk0 + 1]);
        nd = (RoomModel *)((i << 5) + (u32)D_800B4E24_roomModels);
        nd->mtx = ((Rec *)D_800EC410_game.modelPlacements)[i].unk2;
        *nd->model &= 0xFFFF1FFF;
        nd->areaMask = 0xFFFF;
    }
    for (i = 0; i < n; i++) {
        Model_Bind_80015AE0(&D_8013B730_models[i], base + (u16)base[i + 1]);
        q = (u32 *)(((u16)base[i + 6] << 2) + (u32)base);
        D_8013B730_models[i].unk18 = q + *q + 1;
        D_8013B730_models[i].unk74 = base + (u16)base[i + 6] + 1;
        D_8013B730_models[i].unk5C = 0;
        D_8013B730_models[i].unk5E = 0;
        D_8013B730_models[i].unk70 = 0;
        D_8013B730_models[i].unk72 = 0;
        D_8013B730_models[i].unk60 = 0;
        D_8013B730_models[i].unk62 = 0;
        D_8013B730_models[i].unk64 = -0x1000;
    }
    return 0;
}
