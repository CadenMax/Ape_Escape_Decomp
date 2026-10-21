#include "ctx.h"
#include "game.h"
#include "roommodel.h"

typedef struct Rec {
    u16 model;                          // index into Game.modelTable
    u16 rot;                            // placement rotation, stored in RoomModel.rotOrMtx
    u16 x;                              // placement x
    u16 y;                              // placement y
    u16 z;                              // placement z
    u16 padA;
} Rec;

typedef struct Item {
    u8 pad0[0x18];
    u32 *animData;                      // animation data (after the anim table)
    u8 pad1C[0x5C - 0x1C];
    s16 animFrame;                      // current animation frame
    s16 anim;                           // current animation
    s16 dirX;                           // facing direction
    s16 dirY;                           // facing direction y
    s16 dirZ;                           // facing direction z
    u8 pad66[0x70 - 0x66];
    s16 loopAnim;                       // animation started when the current one ends
    s16 flags;                          // bit 0 active, bit 1 half wireframe
    u32 *anims;                         // {start, end} per animation
    u8 pad78[0x88 - 0x78];
} Item;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern Item D_8013B730_models[];

extern void Room_SetAreaBoxes_800433A0(s32);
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
    Room_SetAreaBoxes_800433A0(0);
    // arr is never read; the extra temp changes register allocation, needed for the byte match
    D_800B4E24_roomModels = arr = Mem_Smalloc_8008C17C((D_800EC410_game.modelCount + 1) << 5);

    for (i = 0; i < D_800EC410_game.modelCount; i++) {
        D_800B4E24_roomModels[i].posX = ((Rec *)D_800EC410_game.modelPlacements)[i].x;
        D_800B4E24_roomModels[i].posZ = ((Rec *)D_800EC410_game.modelPlacements)[i].z;
        D_800B4E24_roomModels[i].posY = ((Rec *)D_800EC410_game.modelPlacements)[i].y;
        D_800B4E24_roomModels[i].areaMask = 0;
        RoomModel_Bind_80015C54(&D_800B4E24_roomModels[i], (u32 *)D_800EC410_game.modelTable + (u16)((u32 *)D_800EC410_game.modelTable)[((Rec *)D_800EC410_game.modelPlacements)[i].model + 1]);
        nd = (RoomModel *)((i << 5) + (u32)D_800B4E24_roomModels);
        nd->rotOrMtx = ((Rec *)D_800EC410_game.modelPlacements)[i].rot;
        *nd->model &= 0xFFFF1FFF;
        nd->areaMask = 0xFFFF;
    }

    for (i = 0; i < n; i++) {
        Model_Bind_80015AE0(&D_8013B730_models[i], base + (u16)base[i + 1]);
        q = (u32 *)(((u16)base[i + 6] << 2) + (u32)base);
        D_8013B730_models[i].animData = q + *q + 1;
        D_8013B730_models[i].anims = base + (u16)base[i + 6] + 1;
        D_8013B730_models[i].animFrame = 0;
        D_8013B730_models[i].anim = 0;
        D_8013B730_models[i].loopAnim = 0;
        D_8013B730_models[i].flags = 0;
        D_8013B730_models[i].dirX = 0;
        D_8013B730_models[i].dirY = 0;
        D_8013B730_models[i].dirZ = -0x1000;
    }

    return 0;
}
