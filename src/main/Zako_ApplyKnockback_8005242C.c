#include "ctx.h"
#include "zako.h"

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

typedef struct Struct5242CB {
    u8 pad00[0x18];
    u8 unk18[0xE];
    u16 unk26;
} Struct5242CB;

extern Struct7890 D_800E7890_zakoCtl;
extern s8 D_800E78AF;
extern StructAF410 D_800AF410_knockbackTable[];

extern void Zako_StartKnockback_800522C8(Zako *, void *, s16, s16);

void Zako_ApplyKnockback_8005242C(Zako *arg0, Struct5242CB *arg1) {
    s16 var_a2;
    s16 var_a3;
    StructAF410 *entry;

    switch (D_800E7890_zakoCtl.unk19) {
    case 1:
        var_a2 = (s8) D_800E7890_zakoCtl.unk1A;
        var_a3 = ((s8) D_800E7890_zakoCtl.unk1C << 12) / 360;
        arg0->kbMode = 4;
        break;
    case 2:
        var_a2 = (s8) D_800E7890_zakoCtl.unk1A;
        var_a3 = (s8) D_800E7890_zakoCtl.unk1C;
        arg0->kbMode = 5;
        break;
    default:
        if (arg0->kbForce != 0) {
            arg0->kbMode = arg0->kbForce;
        } else {
            arg0->kbIndex = arg1->unk26;
            if ((arg1->unk26 & 0x3F00) == 0x200) {
                arg0->kbMode = 4;
            } else {
                arg0->kbMode = 5;
            }
        }
        var_a2 = 0x23;
        if (arg0->kbMode == 4) {
            entry = &D_800AF410_knockbackTable[arg0->kbIndex];
            var_a2 = (s8) entry->unk0;
            var_a3 = (entry->unk1 << 12) / 360;
        } else {
            var_a3 = 0x14;
        }
        break;
    }
    if ((s8)arg0->weight == 10) {
        var_a2 = 0;
    } else {
        var_a2 = (var_a2 * (10 - D_800E78AF - (s8)arg0->weight)) / 10;
    }
    Zako_StartKnockback_800522C8(arg0, &arg1->unk18, var_a2, var_a3);
}
