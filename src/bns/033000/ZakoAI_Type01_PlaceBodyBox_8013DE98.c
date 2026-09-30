#include "ctx.h"
#include "zako.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 pad0C[0x14];
    s16 unk20;
    s16 unk22;
} Struct80141168;

extern Struct80141168 D_80141168_type01BodyBox;
extern u8 D_800E78A5;
extern void Zako_DebugDrawBox_800590EC(Struct80141168 *, s16, s16);

void ZakoAI_Type01_PlaceBodyBox_8013DE98(Zako *arg0) {
    D_80141168_type01BodyBox.x = arg0->posX + ((arg0->dir.vx * 115) >> 10);
    D_80141168_type01BodyBox.y = arg0->posY - 0x104;
    D_80141168_type01BodyBox.z = arg0->posZ + ((arg0->dir.vz * 115) >> 10);
    if (D_800E78A5 >= 2) {
        Zako_DebugDrawBox_800590EC(&D_80141168_type01BodyBox, D_80141168_type01BodyBox.unk20, D_80141168_type01BodyBox.unk22);
    }
}
