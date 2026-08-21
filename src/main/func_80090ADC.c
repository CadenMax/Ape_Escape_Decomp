#include "ctx.h"

typedef struct Struct8214 {
    char pad0[0x1E];
    s16 unk1E;
    char pad20[0x18];
} Struct8214;

typedef struct StructB4E24 {
    char pad0[0x1C];
    MATRIX *unk1C;
} StructB4E24;

typedef struct StructEC410 {
    char pad0[0x8214];
    Struct8214 *unk8214;
} StructEC410;

typedef struct Struct90ADC {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8[5];
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
} Struct90ADC;

extern StructEC410 D_800EC410;
extern StructB4E24 *D_800B4E24;

extern void func_8002FCE0(SVECTOR *, MATRIX *);

s32 func_80090ADC(Struct90ADC *arg0) {
    SVECTOR sp10;
    Struct8214 *p;
    s16 i;
    s16 delta;
    s32 ang;

    p = &D_800EC410.unk8214[arg0->unk4];
    if (p->unk1E >= 0) {
        arg0->unk14 += 0x60;
        if (arg0->unk14 >= 0xB5) {
            arg0->unk14 = 0xB4;
        }
    } else if (arg0->unk14 > 0) {
        delta = (s16) (arg0->unk14 / 100) * 8 + 8;
        arg0->unk14 -= delta;
    } else if (arg0->unk16 > 0) {
        arg0->unk14 = -0x10;
    } else {
        arg0->unk14 = 0;
        arg0->unk16 = 0;
    }

    arg0->unk16 += arg0->unk14;
    if (arg0->unk6 < arg0->unk16) {
        arg0->unk16 = arg0->unk6;
    }

    for (i = 0; i < 4; i++) {
        if (arg0->unk8[i + 1] >= 0) {
            ang = (i << 8) + 0x80;
            sp10.vz = 0;
            sp10.vy = 0;
            sp10.vx = 0;
            switch (arg0->unk8[0]) {
            case 0x38:
                sp10.vx = -ang - arg0->unk16;
                while (sp10.vx < -0x400) {
                    sp10.vx += 0x400;
                }
                while (sp10.vx > 0) {
                    sp10.vx -= 0x400;
                }
                break;
            case 0x37:
                sp10.vx = arg0->unk16 + ang;
                while (sp10.vx > 0x400) {
                    sp10.vx -= 0x400;
                }
                while (sp10.vx < 0) {
                    sp10.vx += 0x400;
                }
                break;
            case 0x39:
                sp10.vz = -ang - arg0->unk16;
                while (sp10.vz < -0x400) {
                    sp10.vz += 0x400;
                }
                while (sp10.vz > 0) {
                    sp10.vz -= 0x400;
                }
                break;
            case 0x3A:
                sp10.vz = arg0->unk16 + ang;
                while (sp10.vz > 0x400) {
                    sp10.vz -= 0x400;
                }
                while (sp10.vz < 0) {
                    sp10.vz += 0x400;
                }
                break;
            }
            func_8002FCE0(&sp10, D_800B4E24[arg0->unk8[i + 1]].unk1C);
        }
    }
    return 0;
}
