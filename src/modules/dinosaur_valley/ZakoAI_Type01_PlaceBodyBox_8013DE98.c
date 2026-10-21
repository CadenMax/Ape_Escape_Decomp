#include "ctx.h"
#include "zako.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 pad0C[0x14];
    s16 radius;                         // 0x20 CollisionShape.radius
    s16 height;                         // 0x22 CollisionShape.height
} Struct80141168;

extern Struct80141168 D_80141168_type01BodyBox;
extern u8 D_800E78A5_zakoAreaDisp;
extern void Zako_DebugDrawBox_800590EC(Struct80141168 *, s16, s16);

void ZakoAI_Type01_PlaceBodyBox_8013DE98(Zako *z) {
    D_80141168_type01BodyBox.x = z->posX + ((z->dir.vx * 115) >> 10);
    D_80141168_type01BodyBox.y = z->posY - 0x104;
    D_80141168_type01BodyBox.z = z->posZ + ((z->dir.vz * 115) >> 10);

    if (D_800E78A5_zakoAreaDisp >= 2) {
        Zako_DebugDrawBox_800590EC(&D_80141168_type01BodyBox, D_80141168_type01BodyBox.radius, D_80141168_type01BodyBox.height);
    }
}
