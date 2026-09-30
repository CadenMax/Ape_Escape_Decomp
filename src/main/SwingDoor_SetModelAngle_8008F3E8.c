#include "ctx.h"
#include "roommodel.h"

typedef struct Unk8008F3E8_Obj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    s16 unk8;
} Unk8008F3E8_Obj;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern RoomModel *D_800B4E24_roomModels;
extern void func_8002FCE0(Vec3s *, s32);

s32 SwingDoor_SetModelAngle_8008F3E8(Unk8008F3E8_Obj *arg0, s32 arg1) {
    Vec3s sp10;
    s32 kind;
    s32 val;

    kind = *D_800B4E24_roomModels[arg1].model & 0xF;
    if (kind != 3) {
        return 0;
    }
    switch (arg0->unk0) {
    case 1:
    case 0x65:
        sp10.z = 0;
        sp10.x = 0;
        if (arg0->unk8 & 1) {
            val = arg0->unk6;
        } else {
            val = -(s16) arg0->unk6;
        }
        sp10.y = val;
        break;
    case 3:
    case 0x14:
        if (((arg0->unk8 - 0x3C) & 1) == 0) {
            sp10.z = 0;
            sp10.y = 0;
            if (arg0->unk8 == 0x3C) {
                val = arg0->unk6;
            } else {
                val = -(s16) arg0->unk6;
            }
            sp10.x = val;
        } else {
            sp10.x = 0;
            sp10.y = 0;
            if (arg0->unk8 == 0x3D) {
                val = -(s16) arg0->unk6;
            } else {
                val = arg0->unk6;
            }
            sp10.z = val;
        }
        break;
    default:
        return 0;
    }
    func_8002FCE0(&sp10, D_800B4E24_roomModels[arg1].mtx);
    return 0;
}
