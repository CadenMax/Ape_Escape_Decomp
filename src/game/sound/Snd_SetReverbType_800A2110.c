#include "ctx.h"

extern s16 D_800F76B0_sndReverbType;
extern u16 D_800B4290_sndReverbTable[];

void Snd_SetReverbType_800A2110(s16 type) {
    u16 *spu = (u16 *)0x1F801C00;
    u16 *p;
    u16 i;
    s32 k;
    s16 n;

    D_800F76B0_sndReverbType = type;

    if (type != 0) {
        n = type - 1;
        spu[0x19A / 2] = 0;
        spu[0x198 / 2] = 0;
        spu[0x1AA / 2] |= 0x80;
        spu[0x1A2 / 2] = D_800B4290_sndReverbTable[n * 33];

        for (i = 0; i < 32; i++) {
            p = &spu[0x1C0 / 2 + i];
            k = i + 1;
            *p = D_800B4290_sndReverbTable[n * 33 + k];
        }

        return;
    }

    spu[0x18A / 2] = 0;
    spu[0x188 / 2] = 0;
    spu[0x186 / 2] = 0;
    spu[0x184 / 2] = 0;
    spu[0x1AA / 2] &= 0xFF7F;
}
