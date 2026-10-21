#include "ctx.h"
#include "zako.h"

typedef struct StructAF410 {
    u8 speed;                           // launch speed (kbMode 4)
    s8 angle;                           // launch angle in degrees (kbMode 4): (angle << 12) / 360 feeds rsin/rcos for velY/velZ in Zako_StartKnockback_800522C8
    u8 gravity;                         // added to velY every frame of the airborne knockback (debug kbMode 1 adds zakoCtl value3 instead)
    u8 unk3;
} StructAF410;

typedef struct Struct5242CB {
    u8 pad00[0x18];
    u8 dir[0xE];                        // hitter shape's direction (+0x18), passed to Zako_StartKnockback_800522C8 which builds Matrix_FromDirXZ_80014824 from it to rotate the knockback velocity
    u16 flags;                          // CollisionShape.flags of the hitter: the low byte becomes kbIndex; (flags & 0x3F00) == 0x200 -> kbMode 4 (airborne), else 5 (slide)
} Struct5242CB;

extern ZakoCtl D_800E7890_zakoCtl;
extern s8 D_800E78AF_zakoWeight;
extern StructAF410 D_800AF410_knockbackTable[];

extern void Zako_StartKnockback_800522C8(Zako *, void *, s16, s16);

void Zako_ApplyKnockback_8005242C(Zako *z, Struct5242CB *shape) {
    s16 speed;
    s16 var_a3;
    StructAF410 *entry;

    switch (D_800E7890_zakoCtl.kbMode) {
    case 1:
        speed = (s8) D_800E7890_zakoCtl.value1;
        var_a3 = ((s8) D_800E7890_zakoCtl.value2 << 12) / 360;
        z->kbMode = 4;
        break;
    case 2:
        speed = (s8) D_800E7890_zakoCtl.value1;
        var_a3 = (s8) D_800E7890_zakoCtl.value2;
        z->kbMode = 5;
        break;
    default:
        if (z->kbForce != 0) {
            z->kbMode = z->kbForce;
        } else {
            z->kbIndex = shape->flags;

            if ((shape->flags & 0x3F00) == 0x200) {
                z->kbMode = 4;
            } else {
                z->kbMode = 5;
            }
        }

        speed = 0x23;

        if (z->kbMode == 4) {
            entry = &D_800AF410_knockbackTable[z->kbIndex];
            speed = (s8) entry->speed;
            var_a3 = (entry->angle << 12) / 360;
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

    Zako_StartKnockback_800522C8(z, &shape->dir, speed, var_a3);
}
