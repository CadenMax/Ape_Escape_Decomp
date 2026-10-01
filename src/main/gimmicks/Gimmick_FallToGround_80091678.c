#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[8];
    s16 unkE;
    s16 unk10;
} UnkA80091678;

typedef struct {
    u8 pad0[4];
    u16 unk4;
    u8 pad6[0x10];
    s16 unk16;
} UnkB80091678;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern s32 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

s32 Gimmick_FallToGround_80091678(UnkA80091678 *arg0, UnkB80091678 *arg1) {
    s32 groundY;
    s32 model;

    D_800EC410_game.floorIgnoreObj = arg1->unk4;
    groundY = Ground_GetHeight_80043420(arg0->unk0, arg0->unk2 + arg1->unk16 + 8, arg0->unk4);
    if (groundY < arg0->unk2 + arg1->unk16 + 8) {
        arg1->unk16 = 0;
        model = arg0->unkE;
        arg0->unk2 = groundY;
        if (model >= 0) {
            D_800B4E24_roomModels[model].posY = groundY;
        }
    } else {
        arg1->unk16 += 8;
        model = arg0->unkE;
        arg0->unk2 += arg1->unk16;
        if (model >= 0) {
            D_800B4E24_roomModels[model].posY += arg1->unk16;
        }
    }
    return 0;
}
