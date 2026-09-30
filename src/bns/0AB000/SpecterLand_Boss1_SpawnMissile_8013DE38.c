#include "ctx.h"

typedef struct {
    s16 unk0;
    u16 unk2;
    s16 unk4;
    s16 unk6;
} Vec8;

typedef struct {
    s32  unk00;
    Vec8 unk04[8];
    Vec8 unk44;
    s32  unk4C;
    s32  unk50;
    u8   unk54;
    u8   unk55;
    u8   unk56;
    u8   unk57;
    s16  unk58;
    s16  unk5A;
} Entry;

typedef struct {
    u8   unk00[0x24];
    Vec8 unk24;
} Table;

extern Entry D_80140948_missiles[];
extern Table D_801408C0_bossCtl;

void SpecterLand_Boss1_SpawnMissile_8013DE38(s32 arg0, Vec8 *src) {
    Entry *p;
    s32 i;
    s32 n;

    n = 3;
    p = D_80140948_missiles;
    do {
        if (p->unk54 == 0) {
            p->unk54 = 1;
            p->unk58 = 1;
            p->unk44 = *src;
            p->unk44.unk2 += 0xC0;
            for (i = 0; i < 8; i++) {
                p->unk04[i] = D_801408C0_bossCtl.unk24;
            }
            return;
        }
        p++;
    } while (--n >= 0);
}
