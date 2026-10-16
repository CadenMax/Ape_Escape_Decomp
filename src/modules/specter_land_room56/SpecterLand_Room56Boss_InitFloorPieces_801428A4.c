#include "ctx.h"
#include "room56boss.h"
#include "roommodel.h"

extern RoomModel *D_800B4E24_roomModels;
extern u8 D_801443A4_floorPieceModels[];
extern char D_801443B0_floorPieceHomes[][8];
extern Room56BossFloorPiece D_80145458_floorPieces[];

void SpecterLand_Room56Boss_InitFloorPieces_801428A4(void) {
    s32 i;
    Room56BossFloorPiece *p;

    for (i = 0, p = D_80145458_floorPieces; i < 12; i++, p++) {
        p->active = 0;
        p->model = &D_800B4E24_roomModels[D_801443A4_floorPieceModels[i]];
        memcpy(p->home, D_801443B0_floorPieceHomes[i], 8);
    }
}
