#include "ctx.h"

typedef struct Entity {
    char unk00[0x1E];
    s16 unk1E;
    char unk20[4];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Entity;

extern s32 D_800EC2C8;
extern s32 func_8005656C(Entity *, s32, s32, s32, s32);

s32 func_8013D3FC(Entity *arg0) {
    s32 ret;
    s32 limit;

    ret = 0;
    limit = D_800EC2C8 + 0xAA;
    if ((u32) (arg0->unk1E - limit) < 0x32U) {
        ret = func_8005656C(arg0, arg0->unk24, arg0->unk28, arg0->unk2C, 0xC8) == 0;
    }
    return ret;
}
