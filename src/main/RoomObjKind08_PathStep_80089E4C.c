#include "ctx.h"
#include "player.h"
#include "roommodel.h"
#include "game.h"
#include "rccar.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

typedef struct Struct8008A9FC {
    u16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 unk10;
    u8 pad11;
    u8 unk12;
    u8 pad13;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
} Struct8008A9FC;

typedef struct PathNode {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} PathNode;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void RoomObj_MoveRiders_8008AB4C(Struct8008A9FC *, Vec3s16 *, s16);
extern s16 RoomObj_AreaMask_80088ACC(Struct8008A9FC *);

extern Player D_800EC2A0_player;
extern RCCar D_800F5AE0_rcCar;
extern s16 D_800EC2F8_playerFloorObj;
extern void Player_SetSegment_80066EEC(Struct8008A9FC *, s16 *);
extern void Player_SetClimb_80066E88(s32, s32, s32, s32, s32, s32);
extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void Matrix_FromScale_800147F0(SVECTOR *, MATRIX *);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

s32 RoomObjKind08_PathStep_80089E4C(Struct8008A9FC *arg0, s16 arg1) {
    Vec3s16 d;
    SVECTOR r;
    u16 type;
    s32 t0;
    PathNode *node;
    Player *c;
    RCCar *c2;
    s16 cid;
    s16 x;
    s16 y;
    s16 z;

    if (arg0->unk22 < 0) {
        return 0;
    }
    node = &((PathNode *)D_800EC410_game.pathNodes)[arg0->unk22];
    t0 = arg0->unk12;
    x = node->unk0;
    y = node->unk2;
    z = node->unk4;
    d.x = x - arg0->unk0;
    d.y = y - arg0->unk2;
    d.z = z - arg0->unk4;
    cid = arg1;
    RoomObj_MoveRiders_8008AB4C(arg0, &d, cid);
    type = t0;
    if (type == 0xE) {
        arg0->unk24 += d.x;
        arg0->unk26 += d.y;
        arg0->unk28 += d.z;
        if (D_800EC410_game.playerMode == 6 && D_800EC2F8_playerFloorObj == cid) {
            Player_SetSegment_80066EEC(arg0, &arg0->unk24);
        }
    }
    if ((arg0->unk10 == 0x3B || arg0->unk10 == 0x59) && D_800EC410_game.playerMode == 5 && D_800EC2F8_playerFloorObj == arg1) {
        if (arg0->unk10 == 0x3B) {
            Player_SetClimb_80066E88(x, y, z, arg0->unk6, arg0->unk8, 1);
        } else {
            Player_SetClimb_80066E88(x, y, z, arg0->unk6, arg0->unk8, 0);
        }
    }
    if (arg0->unkE >= 0) {
        D_800B4E24_roomModels[arg0->unkE].posX = x;
        D_800B4E24_roomModels[arg0->unkE].posY = y;
        D_800B4E24_roomModels[arg0->unkE].posZ = z;
        if ((*D_800B4E24_roomModels[arg0->unkE].model & 0xF) == 3) {
            if (type == 8) {
                r.vx = (-node->unk6 / 100 << 12) / 360;
                r.vy = (-node->unk8 / 100 << 12) / 360;
                r.vz = (-node->unkA / 100 << 12) / 360;
                func_8002FCE0(&r, (MATRIX *)D_800B4E24_roomModels[arg0->unkE].mtx);
                cid = arg1;
                c = &D_800EC2A0_player;
                if (c->floorObj == cid) {
                    c->dir.vx = func_8002FC40(-r.vy);
                    c->dir.vz = func_8002FB70(-r.vy);
                    c->posX = D_800B4E24_roomModels[arg0->unkE].posX;
                    c->posZ = D_800B4E24_roomModels[arg0->unkE].posZ;
                }
                c2 = &D_800F5AE0_rcCar;
                if (c2->floorObj == cid) {
                    c2->dir.vx = func_8002FC40(-r.vy);
                    c2->dir.vz = func_8002FB70(-r.vy);
                    c2->posX = D_800B4E24_roomModels[arg0->unkE].posX;
                    c2->posZ = D_800B4E24_roomModels[arg0->unkE].posZ;
                }
            } else {
                r.vx = (node->unk6 << 12) / arg0->unk2A;
                r.vy = (node->unk8 << 12) / arg0->unk2C;
                r.vz = (node->unkA << 12) / arg0->unk2E;
                Matrix_FromScale_800147F0(&r, (MATRIX *)D_800B4E24_roomModels[arg0->unkE].mtx);
                if (D_800EC2A0_player.floorObj == arg1) {
                    D_800EC2A0_player.posY += arg0->unk8 - node->unk8;
                    D_800EC2A0_player.posX = (D_800EC2A0_player.posX < (s16)arg0->unk0) ? D_800EC2A0_player.posX + (arg0->unk6 - node->unk6) : D_800EC2A0_player.posX - (arg0->unk6 - node->unk6);
                    D_800EC2A0_player.posZ = (D_800EC2A0_player.posZ < arg0->unk4) ? D_800EC2A0_player.posZ + (arg0->unkA - node->unkA) : D_800EC2A0_player.posZ - (arg0->unkA - node->unkA);
                }
                if (D_800F5AE0_rcCar.floorObj == arg1) {
                    D_800F5AE0_rcCar.posY += arg0->unk8 - node->unk8;
                    D_800F5AE0_rcCar.posX = (D_800F5AE0_rcCar.posX < (s16)arg0->unk0) ? D_800F5AE0_rcCar.posX + (arg0->unk6 - node->unk6) : D_800F5AE0_rcCar.posX - (arg0->unk6 - node->unk6);
                    D_800F5AE0_rcCar.posZ = (D_800F5AE0_rcCar.posZ < arg0->unk4) ? D_800F5AE0_rcCar.posZ + (arg0->unkA - node->unkA) : D_800F5AE0_rcCar.posZ - (arg0->unkA - node->unkA);
                }
            }
        }
    }
    arg0->unk0 = x;
    arg0->unk2 = y;
    arg0->unk4 = z;
    if (type == 0xC) {
        arg0->unk6 = node->unk6;
        arg0->unk8 = node->unk8;
        arg0->unkA = node->unkA;
    }
    arg0->unk20 = RoomObj_AreaMask_80088ACC(arg0);
    {
        s16 nx = ((PathNode *)D_800EC410_game.pathNodes)[arg0->unk22].unkE;
        arg0->unk32++;
        arg0->unk22 = nx;
    }
    if (node->unkC <= 0) {
        arg0->unk32 = 0;
    }
    return 0;
}
