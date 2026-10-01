#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

typedef struct Arg {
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
} Arg;

extern void RoomModel_RotateByDir_80091CE4(s16, s16, s16);

s32 Gimmick_FlipGateInit_80140C78(Arg *gate) {
    s16 idx;
    RoomObj *obj;

    if (gate->unkA == 0) {
        gate->unk2 = 0;
        idx = gate->unkC;
        if (idx >= 0) {
            obj = (RoomObj *)((u8 *)D_800EC410_game.roomObjs + idx * 0x38);
            obj->flags = (obj->flags & 0xFFF0) | 1;
        }
        idx = gate->unkE;
        if (idx >= 0) {
            obj = (RoomObj *)((u8 *)D_800EC410_game.roomObjs + idx * 0x38);
            obj->flags |= 0x8000;
        }
        idx = gate->unk10;
        if (idx >= 0) {
            obj = (RoomObj *)((u8 *)D_800EC410_game.roomObjs + idx * 0x38);
            obj->flags = (obj->flags & 0xFFF0) | 1;
        }
        idx = gate->unk12;
        if (idx >= 0) {
            obj = (RoomObj *)((u8 *)D_800EC410_game.roomObjs + idx * 0x38);
            obj->flags |= 0x8000;
        }
        gate->unk6 = 0;
    } else {
        gate->unk2 = 2;
        idx = gate->unkC;
        if (idx >= 0) {
            obj = (RoomObj *)((u8 *)D_800EC410_game.roomObjs + idx * 0x38);
            obj->flags |= 0x8000;
        }
        idx = gate->unkE;
        if (idx >= 0) {
            obj = (RoomObj *)((u8 *)D_800EC410_game.roomObjs + idx * 0x38);
            obj->flags = (obj->flags & 0xFFF0) | 1;
        }
        idx = gate->unk10;
        if (idx >= 0) {
            obj = (RoomObj *)((u8 *)D_800EC410_game.roomObjs + idx * 0x38);
            obj->flags |= 0x8000;
        }
        idx = gate->unk12;
        if (idx >= 0) {
            obj = (RoomObj *)((u8 *)D_800EC410_game.roomObjs + idx * 0x38);
            obj->flags = (obj->flags & 0xFFF0) | 1;
        }
        gate->unk6 = 0x400;
        RoomModel_RotateByDir_80091CE4(gate->unk8, gate->unk14, 0x400);
        RoomModel_RotateByDir_80091CE4(gate->unk8, gate->unk16, gate->unk6);
    }
    return 0;
}
