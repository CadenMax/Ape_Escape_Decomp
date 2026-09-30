#include "ctx.h"

typedef struct UnkStruct80145430 {
    s32 unk0;
    s32 unk4;
    s8 unk8;
    s8 unk9;
    s8 unkA;
    s8 unkB;
} UnkStruct80145430;

extern UnkStruct80145430 D_80145430_floorSections[];

void SpecterLand_Boss2_SetFloorSectionState_80142508(s32 arg0, s8 arg1) {
    UnkStruct80145430 *p;
    p = D_80145430_floorSections + arg0;
    p->unk8 = arg1;
}
