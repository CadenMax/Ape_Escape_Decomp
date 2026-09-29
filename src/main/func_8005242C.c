#include "ctx.h"

typedef struct Struct7890 {
    u8 pad00[0x19];
    s8 unk19;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
} Struct7890;

typedef struct StructAF410 {
    u8 unk0;
    s8 unk1;
    u8 unk2;
    u8 unk3;
} StructAF410;

typedef struct Struct5242C {
    u8 pad00[0x7D];
    s8 unk7D;
    u8 pad7E[4];
    u8 unk82;
    u8 unk83;
    u8 pad84[0x57];
    u8 unkDB;
} Struct5242C;

typedef struct Struct5242CB {
    u8 pad00[0x18];
    u8 unk18[0xE];
    u16 unk26;
} Struct5242CB;

extern Struct7890 D_800E7890_zakoCtl;
extern s8 D_800E78AF;
extern StructAF410 D_800AF410[];

extern void func_800522C8(Struct5242C *, void *, s16, s16);

void func_8005242C(Struct5242C *arg0, Struct5242CB *arg1) {
    s16 var_a2;
    s16 var_a3;
    StructAF410 *entry;

    switch (D_800E7890_zakoCtl.unk19) {
    case 1:
        var_a2 = (s8) D_800E7890_zakoCtl.unk1A;
        var_a3 = ((s8) D_800E7890_zakoCtl.unk1C << 12) / 360;
        arg0->unk82 = 4;
        break;
    case 2:
        var_a2 = (s8) D_800E7890_zakoCtl.unk1A;
        var_a3 = (s8) D_800E7890_zakoCtl.unk1C;
        arg0->unk82 = 5;
        break;
    default:
        if (arg0->unkDB != 0) {
            arg0->unk82 = arg0->unkDB;
        } else {
            arg0->unk83 = arg1->unk26;
            if ((arg1->unk26 & 0x3F00) == 0x200) {
                arg0->unk82 = 4;
            } else {
                arg0->unk82 = 5;
            }
        }
        var_a2 = 0x23;
        if (arg0->unk82 == 4) {
            entry = &D_800AF410[arg0->unk83];
            var_a2 = (s8) entry->unk0;
            var_a3 = (entry->unk1 << 12) / 360;
        } else {
            var_a3 = 0x14;
        }
        break;
    }
    if (arg0->unk7D == 10) {
        var_a2 = 0;
    } else {
        var_a2 = (var_a2 * (10 - D_800E78AF - arg0->unk7D)) / 10;
    }
    func_800522C8(arg0, &arg1->unk18, var_a2, var_a3);
}
