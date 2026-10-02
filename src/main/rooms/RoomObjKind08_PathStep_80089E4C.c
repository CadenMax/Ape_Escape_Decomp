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
    u16 x;                              // RoomObj.x (include/roomobj.h:14)
    s16 y;                              // RoomObj.y (include/roomobj.h:15)
    s16 z;                              // RoomObj.z (include/roomobj.h:16)
    s16 sizeX;                          // RoomObj.sizeX (include/roomobj.h:17)
    s16 sizeY;                          // RoomObj.sizeY (include/roomobj.h:18)
    s16 sizeZ;                          // RoomObj.sizeZ (include/roomobj.h:19)
    s16 phase;                          // RoomObj.phase (include/roomobj.h:20)
    s16 model;                          // RoomObj.model (include/roomobj.h:27)
    u8 shape;                           // RoomObj.shape (u8 here: the low byte) (include/roomobj.h:28)
    u8 pad11;
    u8 kind;                            // RoomObj.kind (u8 here: the low byte) (include/roomobj.h:29)
    u8 pad13;
    s16 colFlags;                       // RoomObj.colFlags (include/roomobj.h:30)
    s16 surface;                        // RoomObj.surface (include/roomobj.h:31)
    s16 flags;                          // RoomObj.flags (include/roomobj.h:32)
    s16 radius;                         // RoomObj.radius (include/roomobj.h:33)
    s16 unk1C;
    s16 contact;                        // RoomObj.contact (include/roomobj.h:42)
    s16 areaMask;                       // RoomObj.areaMask (include/roomobj.h:43)
    s16 unk22;
    s16 baseX;                          // RoomObj.baseX (include/roomobj.h:49)
    s16 baseY;                          // RoomObj.baseY (include/roomobj.h:50)
    s16 baseZ;                          // RoomObj.baseZ (include/roomobj.h:51)
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 link;                           // RoomObj.link (include/roomobj.h:61)
    s16 unk32;
} Struct8008A9FC;

typedef struct PathNode {
    s16 x;                              // node position x
    s16 y;                              // node position y
    s16 z;                              // node position z
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 duration;                       // segment length in units of 2 frames (the kind-2 lerp, RoomObjKind02_PathLerp_800893A4); here only <= 0 matters: it resets the step counter unk32
    s16 next;                           // index of the next path node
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

s32 RoomObjKind08_PathStep_80089E4C(Struct8008A9FC *obj, s16 id) {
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

    if (obj->unk22 < 0) {
        return 0;
    }
    node = &((PathNode *)D_800EC410_game.pathNodes)[obj->unk22];
    t0 = obj->kind;
    x = node->x;
    y = node->y;
    z = node->z;
    d.x = x - obj->x;
    d.y = y - obj->y;
    d.z = z - obj->z;
    cid = id;
    RoomObj_MoveRiders_8008AB4C(obj, &d, cid);
    type = t0;
    if (type == 0xE) {
        obj->baseX += d.x;
        obj->baseY += d.y;
        obj->baseZ += d.z;
        if (D_800EC410_game.playerMode == 6 && D_800EC2F8_playerFloorObj == cid) {
            Player_SetSegment_80066EEC(obj, &obj->baseX);
        }
    }
    if ((obj->shape == 0x3B || obj->shape == 0x59) && D_800EC410_game.playerMode == 5 && D_800EC2F8_playerFloorObj == id) {
        if (obj->shape == 0x3B) {
            Player_SetClimb_80066E88(x, y, z, obj->sizeX, obj->sizeY, 1);
        } else {
            Player_SetClimb_80066E88(x, y, z, obj->sizeX, obj->sizeY, 0);
        }
    }
    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posX = x;
        D_800B4E24_roomModels[obj->model].posY = y;
        D_800B4E24_roomModels[obj->model].posZ = z;
        if ((*D_800B4E24_roomModels[obj->model].model & 0xF) == 3) {
            if (type == 8) {
                r.vx = (-node->unk6 / 100 << 12) / 360;
                r.vy = (-node->unk8 / 100 << 12) / 360;
                r.vz = (-node->unkA / 100 << 12) / 360;
                func_8002FCE0(&r, (MATRIX *)D_800B4E24_roomModels[obj->model].rotOrMtx);
                cid = id;
                c = &D_800EC2A0_player;
                if (c->floorObj == cid) {
                    c->dir.vx = func_8002FC40(-r.vy);
                    c->dir.vz = func_8002FB70(-r.vy);
                    c->posX = D_800B4E24_roomModels[obj->model].posX;
                    c->posZ = D_800B4E24_roomModels[obj->model].posZ;
                }
                c2 = &D_800F5AE0_rcCar;
                if (c2->floorObj == cid) {
                    c2->dir.vx = func_8002FC40(-r.vy);
                    c2->dir.vz = func_8002FB70(-r.vy);
                    c2->posX = D_800B4E24_roomModels[obj->model].posX;
                    c2->posZ = D_800B4E24_roomModels[obj->model].posZ;
                }
            } else {
                r.vx = (node->unk6 << 12) / obj->unk2A;
                r.vy = (node->unk8 << 12) / obj->unk2C;
                r.vz = (node->unkA << 12) / obj->unk2E;
                Matrix_FromScale_800147F0(&r, (MATRIX *)D_800B4E24_roomModels[obj->model].rotOrMtx);
                if (D_800EC2A0_player.floorObj == id) {
                    D_800EC2A0_player.posY += obj->sizeY - node->unk8;
                    D_800EC2A0_player.posX = (D_800EC2A0_player.posX < (s16)obj->x) ? D_800EC2A0_player.posX + (obj->sizeX - node->unk6) : D_800EC2A0_player.posX - (obj->sizeX - node->unk6);
                    D_800EC2A0_player.posZ = (D_800EC2A0_player.posZ < obj->z) ? D_800EC2A0_player.posZ + (obj->sizeZ - node->unkA) : D_800EC2A0_player.posZ - (obj->sizeZ - node->unkA);
                }
                if (D_800F5AE0_rcCar.floorObj == id) {
                    D_800F5AE0_rcCar.posY += obj->sizeY - node->unk8;
                    D_800F5AE0_rcCar.posX = (D_800F5AE0_rcCar.posX < (s16)obj->x) ? D_800F5AE0_rcCar.posX + (obj->sizeX - node->unk6) : D_800F5AE0_rcCar.posX - (obj->sizeX - node->unk6);
                    D_800F5AE0_rcCar.posZ = (D_800F5AE0_rcCar.posZ < obj->z) ? D_800F5AE0_rcCar.posZ + (obj->sizeZ - node->unkA) : D_800F5AE0_rcCar.posZ - (obj->sizeZ - node->unkA);
                }
            }
        }
    }
    obj->x = x;
    obj->y = y;
    obj->z = z;
    if (type == 0xC) {
        obj->sizeX = node->unk6;
        obj->sizeY = node->unk8;
        obj->sizeZ = node->unkA;
    }
    obj->areaMask = RoomObj_AreaMask_80088ACC(obj);
    {
        s16 nx = ((PathNode *)D_800EC410_game.pathNodes)[obj->unk22].next;
        obj->unk32++;
        obj->unk22 = nx;
    }
    if (node->duration <= 0) {
        obj->unk32 = 0;
    }
    return 0;
}
