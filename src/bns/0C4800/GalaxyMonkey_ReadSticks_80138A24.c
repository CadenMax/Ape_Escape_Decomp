#include "ctx.h"

typedef struct {
    u8 *data;
    u8 pad4[0xC];
    u8 ax[4];
    SVECTOR v0;
    SVECTOR v1;
    s16 mag0;
    s16 mag1;
    u8 pad28[0x38 - 0x28];
} Stick;

extern Stick D_8013FC48[2];
extern s32 func_80030200(SVECTOR *, SVECTOR *);

void GalaxyMonkey_ReadSticks_80138A24(void) {
    s32 i;
    Stick *p;
    SVECTOR v;

    for (i = 0; i < 2; i++) {
        u8 *d;
        s32 m;

        p = &D_8013FC48[i];
        d = p->data;
        if (d[0] != 0xFF) {
            p->ax[0] = d[4] + 0x80;
            p->ax[1] = d[5] + 0x80;
            p->ax[2] = d[6] + 0x80;
            p->ax[3] = d[7] + 0x80;
        } else {
            d[4] = 0x80;
            d[5] = 0x80;
            d[6] = 0x80;
            d[7] = 0x80;
            *(s32 *)p->ax = 0;
        }
        v.vx = (s8)p->ax[2];
        v.vz = 0;
        v.vy = (s8)p->ax[3];
        m = func_80030200(&v, &p->v0) / 128;
        m = (m < 0x15) ? 0 : m - 0x15;
        m = (m * 127) / 106;
        m = (m > 0x7F) ? 0x7F : m;
        p->mag0 = m;
        p->ax[2] = (p->v0.vx * m) / 4096;
        p->ax[3] = (p->v0.vy * m) / 4096;
        v.vx = (s8)p->ax[0];
        v.vz = 0;
        v.vy = (s8)p->ax[1];
        m = func_80030200(&v, &p->v1) / 128;
        m = (m < 0x15) ? 0 : m - 0x15;
        m = (m * 127) / 106;
        m = (m > 0x7F) ? 0x7F : m;
        p->mag1 = m;
        p->ax[0] = (p->v1.vx * m) / 4096;
        p->ax[1] = (p->v1.vy * m) / 4096;
    }
}
