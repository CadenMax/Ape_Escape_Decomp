#include "ctx.h"
#include "roomgrid.h"
#include "roommodel.h"
#include "game.h"

typedef struct {
    u16 w;
    u16 h;
    s32 n;
    u32 data[1];
} MapHdr;

typedef struct {
    u16 model;
    u16 rot;                            // placement Y rotation: RotMatrixY (RotMatrixY, SDK) builds the type-3 model matrix from it; other types keep it in RoomModel.rotOrMtx
    u16 x;
    u16 y;
    u16 z;
    u16 padA;
} Inst;

typedef struct {
    u8 pad0[4];
    u16 hdrOfs;                         // word offset of the model header in Game.modelTable
} UnkEntry;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern MATRIX D_800E79C0_roomModelMats[];
extern u8 D_800A49C0_strRtModelOver[];

extern RoomModel *Mem_BumpAlloc_8008C298(s32);
extern void RoomModel_Bind_80015C54(RoomModel *, void *);
extern s16 Room_AreaMaskAt_8004628C(s16, s16, s16, s32);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void RotMatrixY(s32, MATRIX *);
extern void printf(u8 *);
extern void exit(s32);

// Room_Enter step: sets up the room's placed models (list D_800EC410_game+0x8230,
// count +0x8288) into D_800B4E24_roomModels, and the ground grid of D_800EC060_roomGrid unless header bit 1 is set;
// more than 0x20 type-3 (own matrix) models prints "RT Model Over!!" and exits.
s32 Room_SetupModels_8003246C(void) {
    s32 i;
    s32 cnt;
    MATRIX *mp;
    RoomModel *o;
    s32 x, y, z;

    D_800EC060_roomGrid.w = ((MapHdr *)D_800EC410_game.roomMap)->w;
    D_800EC060_roomGrid.d = ((MapHdr *)D_800EC410_game.roomMap)->h;

    if (!(*(u32 *)D_800EC410_game.roomHeader & 2)) {
        D_800EC060_roomGrid.colourCount = ((MapHdr *)D_800EC410_game.roomMap)->n;
        D_800EC060_roomGrid.cells = ((MapHdr *)D_800EC410_game.roomMap)->data;
        D_800EC060_roomGrid.colours = &((MapHdr *)D_800EC410_game.roomMap)->data[D_800EC060_roomGrid.w * D_800EC060_roomGrid.d];
        D_800EC060_roomGrid.colourIndices = &((MapHdr *)D_800EC410_game.roomMap)->data[D_800EC060_roomGrid.w * D_800EC060_roomGrid.d] + D_800EC060_roomGrid.colourCount;
        D_800EC060_roomGrid.heights = (s16 *)(D_800EC060_roomGrid.colourIndices + D_800EC060_roomGrid.w * D_800EC060_roomGrid.d * 2);
    }

    // o is never read; the extra temp swaps s0/s1 in the prologue, needed for the byte match
    D_800B4E24_roomModels = (o = Mem_BumpAlloc_8008C298(D_800EC410_game.modelCount << 5));

    for (i = cnt = 0; i < D_800EC410_game.modelCount; i++) {
        RoomModel_Bind_80015C54(&D_800B4E24_roomModels[i], (u8 *)D_800EC410_game.modelTable + ((UnkEntry *)((u8 *)D_800EC410_game.modelTable + ((Inst *)D_800EC410_game.modelPlacements)[i].model * 4))->hdrOfs * 4);
        x = D_800B4E24_roomModels[i].posX = ((Inst *)D_800EC410_game.modelPlacements)[i].x;
        y = D_800B4E24_roomModels[i].posY = ((Inst *)D_800EC410_game.modelPlacements)[i].y;
        z = D_800B4E24_roomModels[i].posZ = ((Inst *)D_800EC410_game.modelPlacements)[i].z;

        switch (*D_800B4E24_roomModels[i].model & 0xFF) {
        case 4:
        case 5:
            D_800B4E24_roomModels[i].areaMask = -1;
            break;
        default:
            D_800B4E24_roomModels[i].areaMask = Room_AreaMaskAt_8004628C(x, y, z, 0);
            break;
        }

        if ((*D_800B4E24_roomModels[i].model & 0xF) != 3) {
            D_800B4E24_roomModels[i].rotOrMtx = ((Inst *)D_800EC410_game.modelPlacements)[i].rot;
        } else {
            D_800B4E24_roomModels[i].rotOrMtx = (s32)&D_800E79C0_roomModelMats[cnt];
            Matrix_Identity_8004639C(&D_800E79C0_roomModelMats[cnt]);
            RotMatrixY(((Inst *)D_800EC410_game.modelPlacements)[i].rot, &D_800E79C0_roomModelMats[cnt]);

            if (++cnt > 0x20) {
                printf(D_800A49C0_strRtModelOver);
                exit(1);
            }
        }

        *D_800B4E24_roomModels[i].model &= 0xFFFF1FFF;
    }

    return 0;
}
