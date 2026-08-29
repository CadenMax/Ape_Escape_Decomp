#include "ctx.h"

typedef struct Entity {
    char unk00[0x24];
    s32 unk24;
    char unk28[0x4];
    s32 unk2C;
    char unk30[0x6A];
    s16 unk9A;
    char unk9C[0x2];
    s16 unk9E;
} Entity;

s32 func_8013E9F8(Entity *arg0) {
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0 = arg0->unk9A - arg0->unk24;
    temp_v0_2 = arg0->unk9E - arg0->unk2C;
    return ((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2)) < 0x121;
}
