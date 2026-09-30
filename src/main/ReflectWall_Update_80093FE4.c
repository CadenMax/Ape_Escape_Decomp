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
extern void func_80030200(SVECTOR *, SVECTOR *);
extern void Sound_PlaySE_800878D0(s32);
extern void Player_SetPush_80066F4C(SVECTOR *, s32);

s32 ReflectWall_Update_80093FE4(SpawnEntry *arg0) {
    SVECTOR sp10;
    u8 sp18[16];
    RoomObj *item;
    s32 d;
    s32 *p;
    s32 e;

    item = &D_800EC410_game.roomObjs[arg0->roomObj];
    switch (arg0->state) {
    case 0:
        if (RoomObj_ContainsPointMargin_80094410(item, &D_800EC2A0_player.posX, arg0->unkC, arg0->unkE) == 0) {
            return 0;
        }
        switch (arg0->unk8) {
        case 0:
        case 2:
            if (D_800EC2A0_player.moveX == 0 || D_800EC2A0_player.moveZ == 0) {
                D_800EC2A0_player.moveX = D_800EC2A0_player.moveZ = 1;
            }
            sp10.vy = 0;
            sp10.vx = -D_800EC2A0_player.moveX;
            sp10.vz = D_800EC2A0_player.moveZ;
            break;
        case 1:
        case 3:
            if (D_800EC2A0_player.moveX == 0 || D_800EC2A0_player.moveZ == 0) {
                D_800EC2A0_player.moveX = D_800EC2A0_player.moveZ = 1;
            }
            sp10.vy = 0;
            sp10.vx = D_800EC2A0_player.moveX;
            sp10.vz = -D_800EC2A0_player.moveZ;
            break;
        case 4:
        case 6:
            d = Collision_DiagonalDistance_80077518(0, &D_800EC2A0_player.posX, item, sp18);
            if (D_800EC410_game.room == 0x54 && arg0->unkC < d) {
                return 0;
            }
            if (ABS(d) > arg0->unkC) {
                return 0;
            }
            if (D_800EC2A0_player.moveX == 0 || D_800EC2A0_player.moveZ == 0) {
                D_800EC2A0_player.moveX = D_800EC2A0_player.moveZ = 1;
            }
            sp10.vy = 0;
            sp10.vx = -D_800EC2A0_player.moveZ;
            sp10.vz = -D_800EC2A0_player.moveX;
            break;
        case 5:
        case 7:
            p = &D_800EC2A0_player.posX;
            e = Collision_DiagonalDistance_80077518(0xC00, p, item, sp18);
            if (ABS(e) > arg0->unkC) {
                return 0;
            }
            if (D_800EC2A0_player.moveX == 0 || D_800EC2A0_player.moveZ == 0) {
                D_800EC2A0_player.moveX = D_800EC2A0_player.moveZ = 1;
            }
            sp10.vx = D_800EC2A0_player.moveZ;
            sp10.vz = D_800EC2A0_player.moveX;
            sp10.vy = 0;
            break;
        }
        D_800EC2A0_player.moveX = sp10.vx * 5;
        D_800EC2A0_player.moveZ = sp10.vz * 5;
        func_80030200(&sp10, &sp10);
        D_800EC2A0_player.dir.vx = sp10.vx;
        D_800EC2A0_player.dir.vz = sp10.vz;
        arg0->state = 1;
        if (D_800EC410_game.room == 0x15) {
            Sound_PlaySE_800878D0(0xB3);
        } else if (D_800EC410_game.room == 0x54) {
            Sound_PlaySE_800878D0(0xB4);
        }
        Player_SetPush_80066F4C(&sp10, arg0->unkA);
        return 0;
    case 1:
        arg0->unk6 += 2;
        if (arg0->unk6 >= arg0->unkA) {
            arg0->state = 2;
            arg0->unk6 = arg0->unkA - 1;
        }
        break;
    case 2:
        arg0->unk6 -= 2;
        if (arg0->unk6 < 0) {
            arg0->state = 0;
            arg0->unk6 = 0;
        }
        break;
    default:
        return 0;
    }
    if (item->model >= 0) {
        D_800B4E24_roomModels[item->model].frame = arg0->unk6 * ((arg0->unk10 + 1) << 12) / arg0->unkA;
    }
    return 0;
}
