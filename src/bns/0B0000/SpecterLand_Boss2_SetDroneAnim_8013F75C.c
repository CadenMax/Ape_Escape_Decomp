#include "ctx.h"

typedef struct AnimFrame {
    u16 unk0;
    u16 unk2;
} AnimFrame;

typedef struct AnimObj {
    u8 pad0[0x5C];
    s16 unk5C;
    u8 pad5E[0x8C - 0x5E];
    AnimFrame *unk8C;
    u16 unk90;
} AnimObj;

void SpecterLand_Boss2_SetDroneAnim_8013F75C(AnimObj *obj, s32 idx) {
    if (obj->unk90 != idx) {
        obj->unk90 = idx;
        obj->unk5C = obj->unk8C[idx].unk0;
    }
}
