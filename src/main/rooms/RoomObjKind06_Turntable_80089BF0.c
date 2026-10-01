#include "ctx.h"
#include "player.h"

typedef struct {
    s16 x;                              // RoomObj.x (include/roomobj.h:14)
    s16 y;                              // RoomObj.y (include/roomobj.h:15)
    s16 z;                              // RoomObj.z (include/roomobj.h:16)
    s16 sizeX;                          // RoomObj.sizeX (include/roomobj.h:17)
    s32 unk8;
    s16 phase;                          // RoomObj.phase (include/roomobj.h:20)
    s16 model;                          // RoomObj.model (include/roomobj.h:27)
    s16 shape;                          // RoomObj.shape (include/roomobj.h:28)
    u16 kind;                           // RoomObj.kind (include/roomobj.h:29)
    s32 unk14;
    s32 unk18;
    s16 unk1C;
    s16 contact;                        // RoomObj.contact (include/roomobj.h:42)
} Unk80089BF0;

extern Player D_800EC2A0_player;

extern s32 func_800145F0(s32 arg0, s32 arg1);
extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_8002FC40(s32 arg0);
extern s32 func_8002FB70(s32 arg0);

s32 RoomObjKind06_Turntable_80089BF0(Unk80089BF0 *obj, s16 id) {
    s32 ang;
    s32 ang2;
    s32 dist;
    s32 sc;
    s16 dx;
    s16 dy;
    s16 dz;

    ang = func_800145F0(D_800EC2A0_player.posZ - obj->z, D_800EC2A0_player.posX - obj->x);
    if (ang < 0) {
        ang += 0x1000;
    }
    if ((obj->kind & 0xF000) == 0) {
        sc = obj->unk1C;
        ang2 = ((((ang * sc) / 4096) + obj->phase) << 12) / sc;
    } else {
        sc = obj->unk1C;
        ang2 = ((((ang * sc) / 4096) - obj->phase) << 12) / sc;
    }
    dist = Vec_Length_80046638(D_800EC2A0_player.posX - obj->x, 0, D_800EC2A0_player.posZ - obj->z);
    dx = ((dist * func_8002FC40(ang)) / 4096) - ((dist * func_8002FC40(ang2)) / 4096);
    dz = ((dist * func_8002FB70(ang)) / 4096) - ((dist * func_8002FB70(ang2)) / 4096);
    dy = 0;
    if (dx == 0 && dz == 0) {
        obj->phase = obj->phase + 1;
    } else {
        obj->phase = 1;
    }
    if (D_800EC2A0_player.floorObj == id) {
        D_800EC2A0_player.posX += dx;
        D_800EC2A0_player.posY += dy;
        D_800EC2A0_player.posZ += dz;
    }
    return 0;
}
