#include "ctx.h"
#include "zako.h"

typedef struct {
    u8 pad0[0x24];
    u16 attack;                         // hitter's attack word: low nibble = damage
} Hit;

extern s8 D_800E78A8_zakoLife;

s32 Zako_TakeDamage_800525C0(Zako *z, Hit *hit) {
    s32 life;

    if (D_800E78A8_zakoLife != 0) {
        life = z->life - (hit->attack & 0xF);
        if (life <= 0) {
            z->life = 0;
            return 1;
        }

        z->life = life;
    }

    return 0;
}
