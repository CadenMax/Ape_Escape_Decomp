#include "ctx.h"

typedef struct {
    s16 x, y, z, pad6;
    s16 vx, vy, vz, padE;
    s8 timer, pad11, object, type;
} Entry;

typedef struct {
    u8 pad[0xE4];
} Object;

extern s32 D_8013F8B0;
extern Entry *D_8013F8B4;
extern Object D_800E6A20_zako[];
extern void func_8013D9C4(Object *, Entry *, s32);

void func_8013DAFC(void) {
    s32 i = 0;

    if (i < D_8013F8B0) {
        do {
            Entry *e = &D_8013F8B4[i];

            if (e->timer != 0) {
                e->timer--;
                if (e->timer != 0) {
                    e->x += e->vx;
                    e->y += e->vy;
                    e->z += e->vz;
                    func_8013D9C4(&D_800E6A20_zako[e->object], e, e->timer);
                }
            }
            i++;
        } while (i < D_8013F8B0);
    }
}
