#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    s16 unk0;
    s16 state;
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
} Ctrl;

extern Game D_800EC410_game;
extern s32 D_801413E8_spinnerSe;
extern RoomModel *D_800B4E24_roomModels;
extern u16 D_800AE9D0_rand1;
extern u8 D_80141240_spinnerPuffFx[];

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, void *);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void func_8002FCE0(SVECTOR *, s32);

#define RAND0() (t = D_800AE9D0_rand1 * 5 + 1, D_800AE9D0_rand1 = t, t >> 8)

// Room object unk1C is the spin speed read by other code (room-objects.md 0x1C "a speed (bns/03E000)").
s32 Gimmick_SpinnerUpdate_8013FC64(Ctrl *c) {
    SVECTOR rot;
    SVECTOR pos;
    RoomObj *obj;
    RoomModel *node;
    s32 a, b;
    s32 spd;
    u16 t;

    obj = &D_800EC410_game.roomObjs[c->unk4];
    if (c->unk8 >= 0) {
        a = D_800EC410_game.spawnEntries[c->unk8].state;
    }
    if (c->unkA >= 0) {
        b = D_800EC410_game.spawnEntries[c->unkA].state;
    }
    if (a == 1 || b == 1) {
        if (c->state == 2) {
            c->unk6 = 0;
        } else {
            c->state = 1;
            if (D_801413E8_spinnerSe < 0) {
                D_801413E8_spinnerSe = Sound_PlayLooped_800879B8(1, 0xAD);
            }
        }
    }
    pos.vz = 0x1400;
    pos.vx = (RAND0() - 0x80) * 3 - 0x300;
    pos.vy = (RAND0() - 0x80) * 3 - 0xC00;
    switch (c->state) {
    case 0:
        spd = 0;
        break;
    case 1:
        if (c->unk10 < ++c->unk6) {
            spd = c->unkE;
            c->unk6 = 0;
            c->state = 2;
            break;
        }
        spd = c->unkE * c->unk6 / c->unk10;
        Sound_SetSEPosVolume_80087C0C(0xAD, D_801413E8_spinnerSe, 0x1000, &D_800B4E24_roomModels[c->unkC].posX);
        Effect_SpawnFrom_8006974C(0xC9, &pos, D_80141240_spinnerPuffFx, 0);
        break;
    case 2:
        spd = c->unkE;
        if (c->unk12 < ++c->unk6) {
            c->state = 3;
            c->unk6 = c->unk10;
        }
        Effect_SpawnFrom_8006974C(0xC8, &pos, D_80141240_spinnerPuffFx, 0);
        break;
    case 3:
        if (--c->unk6 < 0) {
            spd = 0;
            c->unk6 = 0;
            c->state = 0;
            Sound_StopSE_80088144(0xAD, D_801413E8_spinnerSe);
            D_801413E8_spinnerSe = -1;
            break;
        }
        spd = c->unkE * c->unk6 / c->unk10;
        Sound_SetSEPosVolume_80087C0C(0xAD, D_801413E8_spinnerSe, 0x1000, &D_800B4E24_roomModels[c->unkC].posX);
        Effect_SpawnFrom_8006974C(0xC8, &pos, D_80141240_spinnerPuffFx, 0);
        break;
    }
    c->unk14 += spd;
    if (c->unk14 > 360) {
        c->unk14 -= 360;
    }
    rot.vy = 0;
    rot.vx = 0;
    rot.vz = (c->unk14 << 12) / 360;
    node = (RoomModel *)((c->unkC << 5) + (u32)D_800B4E24_roomModels);
    if ((*node->model & 0xF) == 3) {
        func_8002FCE0(&rot, node->mtx);
    }
    obj->unk1C = spd * c->unk16 / c->unkE;
    return 0;
}
