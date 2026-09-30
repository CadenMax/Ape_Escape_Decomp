#include "ctx.h"
#include "roommodel.h"

typedef struct {
    RoomModel *unk00;
    s8 pad04[6];
    u8 unk0A;
    s8 pad0B[0x19];
    char unk24[8];
} Ent;

extern RoomModel *D_800B4E24_roomModels;
extern u8 D_801443A4_floorPieceModels[];
extern char D_801443B0[][8];
extern Ent D_80145458_floorPieces[];

void SpecterLand_Boss2_InitFloorPieces_801428A4(void) {
    s32 i;
    Ent *p;

    for (i = 0, p = D_80145458_floorPieces; i < 12; i++, p++) {
        p->unk0A = 0;
        p->unk00 = &D_800B4E24_roomModels[D_801443A4_floorPieceModels[i]];
        memcpy(p->unk24, D_801443B0[i], 8);
    }
}
