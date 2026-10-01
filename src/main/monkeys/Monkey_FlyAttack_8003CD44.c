#include "ctx.h"

extern void Monkey_FireMissile_80033E10(void);
extern void Monkey_FireGun_80033E6C(s16 arg0);

void Monkey_FlyAttack_8003CD44(s32 kind) {
    switch (kind) {
    case 0:
    case 5:
        Monkey_FireGun_80033E6C(kind);
        break;
    case 1:
        Monkey_FireMissile_80033E10();
        break;
    }
}
