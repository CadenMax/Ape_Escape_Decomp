#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 x, y, z, pad6;
    s16 vx, vy, vz, padE;
    s8 timer, pad11, owner, type;       // D_800E6A20_zako slot of the throwing zako
} Entry;

extern s32 D_8013F8B0_type16ShotCount;
extern Entry *D_8013F8B4_type16Shots;
extern Zako D_800E6A20_zako[];
extern void ZakoAI_Type16_DrawShot_8013D9C4(Zako *, Entry *, s32);

void ZakoAI_Type16_UpdateShots_8013DAFC(void) {
    s32 i = 0;

    if (i < D_8013F8B0_type16ShotCount) {
        do {
            Entry *e = &D_8013F8B4_type16Shots[i];

            if (e->timer != 0) {
                e->timer--;
                if (e->timer != 0) {
                    e->x += e->vx;
                    e->y += e->vy;
                    e->z += e->vz;
                    ZakoAI_Type16_DrawShot_8013D9C4(&D_800E6A20_zako[e->owner], e, e->timer);
                }
            }

            i++;
        } while (i < D_8013F8B0_type16ShotCount);
    }
}
