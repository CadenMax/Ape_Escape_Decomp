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

s32 SwingDoor_SetModelAngle_8008F3E8(Unk8008F3E8_Obj *e, s32 modelIdx) {
    Vec3s rot;
    s32 kind;
    s32 val;

    kind = *D_800B4E24_roomModels[modelIdx].model & 0xF;
    if (kind != 3) {
        return 0;
    }
    switch (e->unk0) {
    case 1:
    case 0x65:
        rot.z = 0;
        rot.x = 0;
        if (e->unk8 & 1) {
            val = e->unk6;
        } else {
            val = -(s16) e->unk6;
        }
        rot.y = val;
        break;
    case 3:
    case 0x14:
        if (((e->unk8 - 0x3C) & 1) == 0) {
            rot.z = 0;
            rot.y = 0;
            if (e->unk8 == 0x3C) {
                val = e->unk6;
            } else {
                val = -(s16) e->unk6;
            }
            rot.x = val;
        } else {
            rot.x = 0;
            rot.y = 0;
            if (e->unk8 == 0x3D) {
                val = -(s16) e->unk6;
            } else {
                val = e->unk6;
            }
            rot.z = val;
        }
        break;
    default:
        return 0;
    }
    func_8002FCE0(&rot, D_800B4E24_roomModels[modelIdx].mtx);
    return 0;
}
