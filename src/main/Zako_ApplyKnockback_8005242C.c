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
extern s8 D_800E78AF_zakoWeight;
extern StructAF410 D_800AF410_knockbackTable[];

extern void Zako_StartKnockback_800522C8(Zako *, void *, s16, s16);

void Zako_ApplyKnockback_8005242C(Zako *z, Struct5242CB *shape) {
    s16 speed;
    s16 var_a3;
    StructAF410 *entry;

    switch (D_800E7890_zakoCtl.unk19) {
    case 1:
        speed = (s8) D_800E7890_zakoCtl.unk1A;
        var_a3 = ((s8) D_800E7890_zakoCtl.unk1C << 12) / 360;
        z->kbMode = 4;
        break;
    case 2:
        speed = (s8) D_800E7890_zakoCtl.unk1A;
        var_a3 = (s8) D_800E7890_zakoCtl.unk1C;
        z->kbMode = 5;
        break;
    default:
        if (z->kbForce != 0) {
            z->kbMode = z->kbForce;
        } else {
            z->kbIndex = shape->unk26;
            if ((shape->unk26 & 0x3F00) == 0x200) {
                z->kbMode = 4;
            } else {
                z->kbMode = 5;
            }
        }
        speed = 0x23;
        if (z->kbMode == 4) {
            entry = &D_800AF410_knockbackTable[z->kbIndex];
            speed = (s8) entry->unk0;
            var_a3 = (entry->unk1 << 12) / 360;
        } else {
            var_a3 = 0x14;
        }
        break;
    }
    if ((s8)z->weight == 10) {
        speed = 0;
    } else {
        speed = (speed * (10 - D_800E78AF_zakoWeight - (s8)z->weight)) / 10;
    }
    Zako_StartKnockback_800522C8(z, &shape->unk18, speed, var_a3);
}
