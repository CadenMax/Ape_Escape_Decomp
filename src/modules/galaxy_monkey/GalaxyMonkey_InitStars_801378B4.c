#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyStar *D_8013FCB8_stars;
extern unsigned short D_800AE9D0_rand1, D_800AE9D2_rand2;
extern void *Mem_Smalloc_8008C17C(int);

void GalaxyMonkey_InitStars_801378B4(void)
{
    int i;
    D_8013FCB8_stars = Mem_Smalloc_8008C17C(0x300);

    for (i = 0; i < 64; i++) {
        unsigned int base = (unsigned int)D_8013FCB8_stars;
        unsigned short *particle = (unsigned short *)(i * 12 + base);
        unsigned int random, random2;
        random2 = D_800AE9D2_rand2 * 5 + 1;
        random = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D2_rand2 = random2;
        particle[0] = random2 & 0x1FF;
        D_800AE9D0_rand1 = random;
        particle[2] = ((random >> 8) & 3) + 1;
        particle[1] = (D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 8;
        *(unsigned int *)(particle + 4) = 0xFFFFFF;
    }
}
