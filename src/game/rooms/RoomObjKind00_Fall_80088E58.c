#include "ctx.h"
#include "roommodel.h"

typedef struct Struct80088E58 {
    s16 x;                              // RoomObj.x (include/roomobj.h:14)
    s16 y;                              // RoomObj.y (include/roomobj.h:15)
    s16 z;                              // RoomObj.z (include/roomobj.h:16)
    s16 sizeX;                          // RoomObj.sizeX (include/roomobj.h:17)
    s16 sizeY;                          // RoomObj.sizeY (include/roomobj.h:18)
    s16 sizeZ;                          // RoomObj.sizeZ (include/roomobj.h:19)
    s16 phase;                          // RoomObj.phase (include/roomobj.h:20)
    s16 model;                          // RoomObj.model (include/roomobj.h:27)
    s16 shape;                          // RoomObj.shape (include/roomobj.h:28)
    s16 kind;                           // RoomObj.kind (include/roomobj.h:29)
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
    s16 unk34;
    s16 unk36;
} Struct80088E58;

typedef struct Regs {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Regs;

extern RoomModel *D_800B4E24_roomModels;
extern struct StructEC410 {
    s8 pad0[0x82A0];
    s16 skipAreaFloor;                  // Game.skipAreaFloor (game.h:193)
} D_800EC410_game;

extern s32 RoomObj_ProbePoint_8008BF2C(Struct80088E58 *, SVECTOR *);
extern s16 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

s32 RoomObjKind00_Fall_80088E58(Struct80088E58 *obj) {
    Regs *regs = (Regs *)0x1F8003F0;
    SVECTOR probe;
    s16 h;
    s16 d;
    s16 t;

    if (obj->y >= 0xC01) {
        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].areaMask = 0;
        }

        return 0;
    }

    RoomObj_ProbePoint_8008BF2C(obj, &probe);
    D_800EC410_game.skipAreaFloor = 1;
    h = Ground_GetHeight_80043420(probe.vx, probe.vy, probe.vz);

    if (regs->unk8 == 1 && regs->unk0 < 0) {
        h = 0x7FFF;
    }

    if (obj->unk32 > 0) {
        if (obj->y >= h) {
            obj->unk1C = 0;
            obj->unk34 = 0;
            return 0;
        }

        t = --obj->unk32;
        d = (1 - (s16)(t % 2) * 2) * 32;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posY += d;
        }

        obj->y += d;
        return 0;
    } else {
        u16 e = obj->unk1C + 8;
        obj->unk1C = e;

        if (obj->y + (s16)e > h) {
            d = h - obj->y;
            obj->unk1C = 0;
            obj->unk34 = 0;
        } else {
            d = e;
        }
    }

    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posY += d;
    }

    obj->y += d;
    return 0;
}
