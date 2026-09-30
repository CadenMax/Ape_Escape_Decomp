#include "ctx.h"
#include "player.h"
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
} Ctrl;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern Player D_800EC2A0_player;
extern RoomModel *D_800B4E24_roomModels;
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s32 func_800303E0(s32);

extern s32 Gimmick_FallingFloorMonkeyOn_80141034(RoomObj *);
extern void Effect_Spawn_80069918(s32, RoomObj *);
extern void Effect_SpawnRipple_8006EF68(RoomObj *);
extern void Effect_SpawnRings_800702E4(RoomObj *, void *, s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern u8 D_800B1E04_waterRing[];

static inline void set_y(RoomObj *o, s16 y) {
    o->y = y;
    if (o->model >= 0) {
        D_800B4E24_roomModels[o->model].posY = y;
    }
}

s32 Gimmick_FallingFloorUpdate_80140D4C(Ctrl *ctrl) {
    RoomObj *o = &D_800EC410_game.roomObjs[ctrl->unk4];
    s32 dx, dy, dz;
    s32 d;
    s16 v;

    switch (ctrl->state) {
    case 0:
        d = Gimmick_FallingFloorMonkeyOn_80141034(o);
        if (D_800EC2F8_playerFloorObj == ctrl->unk4 || d != 0) {
            ctrl->state = 1;
            ctrl->unk6 = 0;
        }
        break;
    case 1:
        ctrl->unk6++;
        if (ctrl->unk8 < ctrl->unk6) {
            ctrl->state = 2;
            ctrl->unk6 = 0;
            ctrl->unk14 = 0;
            if (ctrl->unk10 != 0) {
                Effect_Spawn_80069918(0x100, o);
                Effect_SpawnRipple_8006EF68(o);
                Effect_SpawnRings_800702E4(o, D_800B1E04_waterRing, 1, 0, 0);
                Sound_PlaySE_800878D0(0x72);
            }
        }
        break;
    case 2:
        ctrl->unk6 += ctrl->unkA;
        ctrl->unk14 += ctrl->unk6;
        if (ctrl->unkC < ctrl->unk14) {
            ctrl->state = 3;
            ctrl->unk6 = 0;
            if (ctrl->unk10 == 0) {
                o->flags |= 0x8000;
                v = o->baseY;
                o->y = v;
                if (o->model >= 0) {
                    D_800B4E24_roomModels[o->model].posY = v;
                    D_800B4E24_roomModels[o->model].areaMask = 0;
                }
            } else {
                set_y(o, o->baseY + ctrl->unkC);
            }
        } else {
            set_y(o, o->baseY + ctrl->unk14);
        }
        break;
    case 3:
        dx = D_800EC2A0_player.posX - o->x;
        dy = D_800EC2A0_player.posY - o->y;
        dz = D_800EC2A0_player.posZ - o->z;
        d = func_800303E0(dx * dx + dy * dy + dz * dz);
        if (ctrl->unkE < d) {
            ctrl->state = 0;
            ctrl->unk6 = 0;
            if (ctrl->unk10 == 0) {
                o->flags &= 0x7FFF;
                if (o->model >= 0) {
                    D_800B4E24_roomModels[o->model].areaMask = 0xFFFF;
                }
            } else {
                set_y(o, o->baseY);
            }
        }
        break;
    }
    return 0;
}
