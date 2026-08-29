#include "ctx.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3s32;

typedef struct {
    u8 pad[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Obj8013DED0;

extern Vec3s32 D_80140B80;

void func_8013DED0(Obj8013DED0 *arg0) {
    arg0->unk24 = D_80140B80.x;
    arg0->unk28 = D_80140B80.y - 0x32;
    arg0->unk2C = D_80140B80.z;
}
