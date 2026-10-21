#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyPlayer D_8013FC48_playersPl[2];
extern s32 VectorNormalSS(SVECTOR *, SVECTOR *);

void GalaxyMonkey_ReadSticks_80138A24(void) {
    s32 i;
    GalaxyPlayer *p;
    SVECTOR v;

    for (i = 0; i < 2; i++) {
        PadRecv *d;
        s32 m;

        p = &D_8013FC48_playersPl[i];
        d = p->recv;
        if (d->status != 0xFF) {
            p->stick[0] = d->rx + 0x80;
            p->stick[1] = d->ry + 0x80;
            p->stick[2] = d->lx + 0x80;
            p->stick[3] = d->ly + 0x80;
        } else {
            d->rx = 0x80;
            d->ry = 0x80;
            d->lx = 0x80;
            d->ly = 0x80;
            *(s32 *)p->stick = 0;
        }

        v.vx = (s8)p->stick[2];
        v.vz = 0;
        v.vy = (s8)p->stick[3];
        m = VectorNormalSS(&v, &p->moveDir) / 128;
        m = (m < 0x15) ? 0 : m - 0x15;
        m = (m * 127) / 106;
        m = (m > 0x7F) ? 0x7F : m;
        p->moveMag = m;
        p->stick[2] = (p->moveDir.vx * m) / 4096;
        p->stick[3] = (p->moveDir.vy * m) / 4096;
        v.vx = (s8)p->stick[0];
        v.vz = 0;
        v.vy = (s8)p->stick[1];
        m = VectorNormalSS(&v, &p->aimDir) / 128;
        m = (m < 0x15) ? 0 : m - 0x15;
        m = (m * 127) / 106;
        m = (m > 0x7F) ? 0x7F : m;
        p->aimMag = m;
        p->stick[0] = (p->aimDir.vx * m) / 4096;
        p->stick[1] = (p->aimDir.vy * m) / 4096;
    }
}
