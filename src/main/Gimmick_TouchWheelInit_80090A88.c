#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} StructArg0;

// Gimmick init paired with Gimmick_TouchWheelUpdate_80090ADC in 14 handler tables: loop handle unk12 = -1, clears unk14/unk16/state, unk6 = the box's sizeY * 2.
s32 Gimmick_TouchWheelInit_80090A88(StructArg0 *arg0) {
    s32 idx;
    RoomObj *table;
    RoomObj *entry;

    idx = arg0->unk4;
    table = D_800EC410_game.roomObjs;
    arg0->unk12 = -1;
    arg0->unk14 = 0;
    arg0->unk16 = 0;
    arg0->unk2 = 0;
    entry = (RoomObj *)((u8 *)table + idx * 0x38);
    arg0->unk6 = (s16) (entry->sizeY * 2);
    return 0;
}
