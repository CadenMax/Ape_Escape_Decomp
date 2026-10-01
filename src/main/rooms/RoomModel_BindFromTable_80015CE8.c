#include "ctx.h"
#include "game.h"

typedef struct {
    u8 pad00[4];
    u16 unk4;
} UnkEntry;

extern Game D_800EC410_game;
extern void RoomModel_Bind_80015C54(s32 arg0, void *arg1);

void RoomModel_BindFromTable_80015CE8(s32 rm, s32 idx) {
    idx = ((UnkEntry *)((u8 *)D_800EC410_game.modelTable + idx * 4))->unk4;
    RoomModel_Bind_80015C54(rm, (u8 *)D_800EC410_game.modelTable + idx * 4);
}
