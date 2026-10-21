#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"
#define ABS(x) (((x) < 0) ? -(x) : (x))

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern Player D_800EC2A0_player;

extern s32 RoomObj_ContainsPointMargin_80094410(RoomObj *, s32 *, s32, s32);
extern s32 Collision_DiagonalDistance_80077518(s32, s32 *, RoomObj *, void *);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern void Sound_PlaySE_800878D0(s32);
extern void Player_SetPush_80066F4C(SVECTOR *, s32);

s32 ReflectWall_Update_80093FE4(Mechanism *ent) {
    SVECTOR push;
    u8 foot[16];
    RoomObj *item;
    s32 d;
    s32 *p;
    s32 e;

    item = &D_800EC410_game.roomObjs[ent->roomObj];
    // unkC/unkE are the x/z margins around the box (unkC also the largest diagonal distance), unkA the push frames and animation length, unk6 the animation counter, unk10 + 1 the model's frame count
    switch (ent->state) {
    case 0:
        if (RoomObj_ContainsPointMargin_80094410(item, &D_800EC2A0_player.posX, ent->unkC, ent->unkE) == 0) {
            return 0;
        }

        switch (ent->unk8) {
        case 0:
        case 2:
            if (D_800EC2A0_player.moveX == 0 || D_800EC2A0_player.moveZ == 0) {
                D_800EC2A0_player.moveX = D_800EC2A0_player.moveZ = 1;
            }

            push.vy = 0;
            push.vx = -D_800EC2A0_player.moveX;
            push.vz = D_800EC2A0_player.moveZ;
            break;
        case 1:
        case 3:
            if (D_800EC2A0_player.moveX == 0 || D_800EC2A0_player.moveZ == 0) {
                D_800EC2A0_player.moveX = D_800EC2A0_player.moveZ = 1;
            }

            push.vy = 0;
            push.vx = D_800EC2A0_player.moveX;
            push.vz = -D_800EC2A0_player.moveZ;
            break;
        case 4:
        case 6:
            d = Collision_DiagonalDistance_80077518(0, &D_800EC2A0_player.posX, item, foot);
            if (D_800EC410_game.room == 0x54 && ent->unkC < d) {
                return 0;
            }

            if (ABS(d) > ent->unkC) {
                return 0;
            }

            if (D_800EC2A0_player.moveX == 0 || D_800EC2A0_player.moveZ == 0) {
                D_800EC2A0_player.moveX = D_800EC2A0_player.moveZ = 1;
            }

            push.vy = 0;
            push.vx = -D_800EC2A0_player.moveZ;
            push.vz = -D_800EC2A0_player.moveX;
            break;
        case 5:
        case 7:
            p = &D_800EC2A0_player.posX;
            e = Collision_DiagonalDistance_80077518(0xC00, p, item, foot);
            if (ABS(e) > ent->unkC) {
                return 0;
            }

            if (D_800EC2A0_player.moveX == 0 || D_800EC2A0_player.moveZ == 0) {
                D_800EC2A0_player.moveX = D_800EC2A0_player.moveZ = 1;
            }

            push.vx = D_800EC2A0_player.moveZ;
            push.vz = D_800EC2A0_player.moveX;
            push.vy = 0;
            break;
        }

        D_800EC2A0_player.moveX = push.vx * 5;
        D_800EC2A0_player.moveZ = push.vz * 5;
        VectorNormalSS(&push, &push);
        D_800EC2A0_player.dir.vx = push.vx;
        D_800EC2A0_player.dir.vz = push.vz;
        ent->state = 1;

        if (D_800EC410_game.room == 0x15) {
            Sound_PlaySE_800878D0(0xB3);
        } else if (D_800EC410_game.room == 0x54) {
            Sound_PlaySE_800878D0(0xB4);
        }

        Player_SetPush_80066F4C(&push, ent->unkA);
        return 0;
    case 1:
        ent->unk6 += 2;
        if (ent->unk6 >= ent->unkA) {
            ent->state = 2;
            ent->unk6 = ent->unkA - 1;
        }
        break;
    case 2:
        ent->unk6 -= 2;
        if (ent->unk6 < 0) {
            ent->state = 0;
            ent->unk6 = 0;
        }
        break;
    default:
        return 0;
    }

    if (item->model >= 0) {
        D_800B4E24_roomModels[item->model].frame = ent->unk6 * ((ent->unk10 + 1) << 12) / ent->unkA;
    }

    return 0;
}
