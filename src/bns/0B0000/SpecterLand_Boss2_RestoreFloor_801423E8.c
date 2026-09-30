#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
    u8  flag;
    u8  pad2[3];
} Thing;

extern Thing D_80145430_floorSections[];
extern void Gimmick_Signal_8005B8A0(s32, s32, s32);

void SpecterLand_Boss2_RestoreFloor_801423E8(void) {
    s32 i;
    Thing *p1;
    Thing *p2;

    for (i = 0; i < 3; i++) {
        D_80145430_floorSections[i].flag = 1;
        Gimmick_Signal_8005B8A0(9, i + 1, 0);
    }

    D_80145430_floorSections[0].x = 0;
    D_80145430_floorSections[0].y = -0x3000;
    D_80145430_floorSections[0].z = 0x8FC;
    D_80145430_floorSections[1].x = -0x708;
    p1 = &D_80145430_floorSections[1];
    p1->y = -0x3000;
    p1->z = 0xCD0;
    D_80145430_floorSections[2].x = 0x708;
    p2 = &D_80145430_floorSections[2];
    p2->y = -0x3000;
    p2->z = 0xCD0;
}
