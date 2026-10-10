#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Entry {
    u8 pad0[0x18];
    u16 unk18;
    u8 pad1A[0x1E];
} Entry;

extern Game D_800EC410_game;

typedef struct Arg {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj (index into D_800EC410_game.roomObjs)
    s16 angle;                          // model rotation, 0 / 0x400 / 0x800, +0x20 per frame while turning
    s16 dir;                            // direction for RoomModel_RotateByDir (picks the rotation axis/sign)
    s16 unkA;                           // non-zero starts it already turned (state 2, angle 0x400); Gimmick_SaveState_8005B150 writes a saved state into unkA for types 2, 3, 5-7, 9, 12, 13, 23, 24, 32-35, but this entry's type comes from room data (unverified)
    u16 boxIds;                         // room objects solid at angle 0 (high byte) and at 0x400 (low byte)
    u16 touchIds1;                      // pair of room objects (high/low byte) whose attack-shape hit (RoomObj.contact) starts the turn 0 -> 0x400
    u16 touchIds2;                      // pair of room objects whose attack-shape hit starts the turn 0x400 -> 0x800
    s16 model;                          // room model it turns
} Arg;

extern void RoomModel_RotateByDir_80091CE4(s16, s16, s16);

s32 Gimmick_RotateDoorInit_80140B58(Arg *self) {
    s32 t;
    s32 u;
    s32 c0 = self->boxIds >> 8;
    s32 c1 = self->boxIds & 0xFF;
    s32 e0 = self->touchIds1 >> 8;
    s32 e1 = self->touchIds1 & 0xFF;
    s32 g0 = self->touchIds2 >> 8;
    s32 g1 = self->touchIds2 & 0xFF;
    Entry *e;

    if (self->unkA == 0) {
        self->state = 0;
        t = c0;
        if (t >= 0) {
            e = (Entry *)((u8 *)D_800EC410_game.roomObjs + t * 0x38);
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
        }
        t = c1;
        if (t >= 0) {
            e = (Entry *)((u8 *)D_800EC410_game.roomObjs + t * 0x38);
            e->unk18 |= 0x8000;
        }
        t = e0;
        if (t >= 0) {
            e = (Entry *)((u8 *)D_800EC410_game.roomObjs + t * 0x38);
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
        }
        t = e1;
        if (t >= 0) {
            e = (Entry *)((u8 *)D_800EC410_game.roomObjs + t * 0x38);
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
        }
        u = g0;
        if (u >= 0) {
            e = (Entry *)((u8 *)D_800EC410_game.roomObjs + u * 0x38);
            e->unk18 |= 0x8000;
        }
        u = g1;
        if (u >= 0) {
            e = (Entry *)((u8 *)D_800EC410_game.roomObjs + u * 0x38);
            e->unk18 |= 0x8000;
        }
        self->angle = 0;
    } else {
        self->state = 2;
        t = c0;
        if (t >= 0) {
            e = (Entry *)((u8 *)D_800EC410_game.roomObjs + t * 0x38);
            e->unk18 |= 0x8000;
        }
        t = c1;
        if (t >= 0) {
            e = (Entry *)((u8 *)D_800EC410_game.roomObjs + t * 0x38);
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
        }
        t = e0;
        if (t >= 0) {
            e = (Entry *)((u8 *)D_800EC410_game.roomObjs + t * 0x38);
            e->unk18 |= 0x8000;
        }
        t = e1;
        if (t >= 0) {
            e = (Entry *)((u8 *)D_800EC410_game.roomObjs + t * 0x38);
            e->unk18 |= 0x8000;
        }
        u = g0;
        if (u >= 0) {
            e = (Entry *)((u8 *)D_800EC410_game.roomObjs + u * 0x38);
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
        }
        u = g1;
        if (u >= 0) {
            e = (Entry *)((u8 *)D_800EC410_game.roomObjs + u * 0x38);
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
        }
        self->angle = 0x400;
        RoomModel_RotateByDir_80091CE4(self->dir, self->model, 0x400);
    }
    return 0;
}
