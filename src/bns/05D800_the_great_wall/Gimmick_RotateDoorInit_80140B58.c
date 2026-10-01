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
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    s16 unk12;
} Arg;

extern void RoomModel_RotateByDir_80091CE4(s16, s16, s16);

s32 Gimmick_RotateDoorInit_80140B58(Arg *self) {
    s32 t;
    s32 u;
    s32 c0 = self->unkC >> 8;
    s32 c1 = self->unkC & 0xFF;
    s32 e0 = self->unkE >> 8;
    s32 e1 = self->unkE & 0xFF;
    s32 g0 = self->unk10 >> 8;
    s32 g1 = self->unk10 & 0xFF;
    Entry *e;

    if (self->unkA == 0) {
        self->unk2 = 0;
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
        self->unk6 = 0;
    } else {
        self->unk2 = 2;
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
        self->unk6 = 0x400;
        RoomModel_RotateByDir_80091CE4(self->unk8, self->unk12, 0x400);
    }
    return 0;
}
