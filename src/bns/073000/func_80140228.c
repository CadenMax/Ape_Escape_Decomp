#include "ctx.h"

typedef struct Entity {
    /* 0x00 */ char pad0[0x24];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ char pad30[0x2C];
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ char pad5E[0x21];
    /* 0x7F */ s8 unk7F;
    /* 0x80 */ s8 unk80;
    /* 0x81 */ char pad81[0x7];
    /* 0x88 */ u16 *unk88;
    /* 0x8C */ char pad8C[0xE];
    /* 0x9A */ s16 unk9A;
    /* 0x9C */ s16 unk9C;
    /* 0x9E */ s16 unk9E;
    /* 0xA0 */ char padA0[0xA];
    /* 0xAA */ s16 unkAA;
    /* 0xAC */ char padAC[0x34];
    /* 0xE0 */ u32 unkE0;
} Entity;

extern s32 Math_AngleXZ_80046360(s32, s32);

void func_80140228(Entity *arg0) {
    s32 temp_v0;
    s32 temp_v1;
    s32 var_v0;

    arg0->unk80 = 4;
    arg0->unk7F = 0;
    arg0->unk5C = *arg0->unk88;
    arg0->unkE0 = arg0->unkE0 & 0xFF3FFFFF;
    temp_v0 = Math_AngleXZ_80046360(arg0->unk9A - arg0->unk24, arg0->unk9E - arg0->unk2C);
    temp_v1 = temp_v0 + 0x1000;
    var_v0 = temp_v1;
    if (temp_v1 < 0) {
        var_v0 = temp_v0 + 0x1FFF;
    }
    arg0->unkAA = (s16) (temp_v1 - ((var_v0 >> 12) << 12));
}
