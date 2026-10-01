#include "ctx.h"
extern u16 D_800B3990_sndPitchTable[];
u16 Snd_CalcPitch_8009E674(u8 note, u8 base, s8 fine, u8 pb, u8 range) {
    if (base >= note) {
        u16 *tbl = D_800B3990_sndPitchTable;
        s32 d = base - note;
        s32 oct = d / 12;
        s32 t, r, k1, k2, k3;
        r = d - oct * 12;
        k1 = r * 16;
        t = ((range * (pb - 0x40)) >> 2) + 0xD0;
        k2 = k1 + t;
        k3 = k2 + fine;
        return tbl[k3] << oct;
    } else {
        u16 *tbl = D_800B3990_sndPitchTable;
        s32 d = note - base;
        s32 oct = d / 12;
        s32 t, r, k1, k2, k3;
        r = d - oct * 12;
        k1 = (12 - r) * 16;
        t = ((range * (pb - 0x40)) >> 2) + 0xD0;
        k2 = k1 + t;
        k3 = k2 + fine;
        return tbl[k3] >> (oct + 1);
    }
}
