#include "ctx.h"

typedef struct Unk80144AA8 {
    /* 0x00 */ u8 unk00[0x24];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ u8 unk30[0x5C];
    /* 0x8C */ u8 unk8C[0x6];
    /* 0x92 */ s8 unk92;
    /* 0x93 */ u8 unk93[0x7];
    /* 0x9A */ s16 unk9A;
    /* 0x9C */ s16 unk9C;
    /* 0x9E */ s16 unk9E;
} Unk80144AA8;

extern Unk80144AA8 D_80144AA8_drones[2];

extern void SpecterLand_Boss2_BindPartModel_8013D000(s32, Unk80144AA8 *, void *);
extern void SpecterLand_Boss2_SetDroneAnim_8013F75C(Unk80144AA8 *, s32);

void SpecterLand_Boss2_InitDrones_8013F86C(void) {
    s32 i;
    Unk80144AA8 *p;
    s32 a;
    s32 b;

    i = 0;
    p = D_80144AA8_drones;
    a = -0x3200;
    b = 0xBD2;
    do {
        SpecterLand_Boss2_BindPartModel_8013D000(8, p, p->unk8C);
        SpecterLand_Boss2_SetDroneAnim_8013F75C(p, 0);
        p->unk9A = i * 0x41C - 0x20E;
        p->unk92 = 0;
        p->unk24 = (s16)(i * 0x41C - 0x20E);
        p->unk28 = a;
        p->unk2C = b;
        p->unk9C = 0;
        i++;
        p++;
    } while (i < 2);
}
