#include "ctx.h"

typedef struct Unk801426D4 {
    s16 x;                              // 0x00 RoomObj.x
    s16 y;                              // 0x02 RoomObj.y
    s16 z;                              // 0x04 RoomObj.z
    s16 sizeX;                          // 0x06 RoomObj.sizeX
    s16 sizeY;                          // 0x08 RoomObj.sizeY (the y band is baseY +- sizeY)
    s16 sizeZ;                          // 0x0A RoomObj.sizeZ
    s8 pad[0x18];
    s16 baseX;                          // 0x24 RoomObj.baseX
    s16 baseY;                          // 0x26 RoomObj.baseY
    s16 baseZ;                          // 0x28 RoomObj.baseZ
} Unk801426D4;

typedef struct UnkArg1 {
    s16 rangeX;                         // x half-range around baseX
    s16 rangeZ;                         // z half-range around baseZ
} UnkArg1;

extern s32 D_800EC2C4_playerPosX;
extern s32 D_800EC2C8_playerPosY;
extern s32 D_800EC2CC_playerPosZ;

s32 Mechanism_PlayerNearBase_801426D4(Unk801426D4 *obj, UnkArg1 *range) {
    s32 z = obj->baseZ;
    s32 rz = range->rangeZ;
    s32 tz = D_800EC2CC_playerPosZ - z;

    if (tz >= 0 ? (tz < rz) : (z - D_800EC2CC_playerPosZ < rz)) {
        s32 x = obj->baseX;
        s32 rx = range->rangeX;
        s32 tx = D_800EC2C4_playerPosX - x;

        if (tx >= 0 ? (tx < rx) : (x - D_800EC2C4_playerPosX < rx)) {
            s32 y = obj->baseY;
            s32 h = obj->sizeY;

            if (D_800EC2C8_playerPosY < y + h && y - h < D_800EC2C8_playerPosY) {
                return 1;
            }
        }
    }

    return 0;
}
