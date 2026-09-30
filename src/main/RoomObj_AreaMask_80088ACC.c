#include "ctx.h"

typedef struct Struct8008900C {
    s16 unk0;
    s16 unk2;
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
    s16 unk34;
    s16 unk36;
} Struct8008900C;

extern s16 RoomObj_QuadrantBit_80088A94(s16, s16);

s16 RoomObj_AreaMask_80088ACC(Struct8008900C *arg0) {
    s16 x;
    s16 z;
    s16 dx;
    s16 dz;
    s16 xp;
    s16 zp;
    s16 ret;

    x = arg0->unk0;
    dx = arg0->unk6;
    z = arg0->unk4;
    dz = arg0->unkA;
    xp = x + dx;
    zp = z + dz;
    ret = RoomObj_QuadrantBit_80088A94(xp, zp);
    ret |= RoomObj_QuadrantBit_80088A94((s16)(x - dx), zp);
    ret |= RoomObj_QuadrantBit_80088A94((s16)(x - dx), (s16)(z - dz));
    ret |= RoomObj_QuadrantBit_80088A94(xp, (s16)(z - dz));
    return ret;
}
