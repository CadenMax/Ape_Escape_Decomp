#include "ctx.h"

typedef struct Entry {
    u8 unk00[0x92];
    u8 unk92;
    u8 unk93;
    u8 unk94[0x8];
    s16 unk9C;
    u8 unk9E[0x2];
} Entry;

extern u8 D_80144BF7;
extern s32 D_800EC2C4_playerPosX;
extern Entry D_80144AA8_drones[];

void SpecterLand_Boss2_DronesAttack_8013F964(void) {
    Entry *p;
    s32 i;
    u8 mode;

    mode = D_80144BF7;
    if (mode == 1) {
        p = &D_80144AA8_drones[0];
        if (D_800EC2C4_playerPosX > 0) {
            p++;
        }
        if (p->unk92 == 3) {
            p->unk92 = 4;
            p->unk9C = 0;
            p->unk93 = mode;
        }
    } else {
        i = 0;
        p = &D_80144AA8_drones[0];
        for (; i < 2; i++) {
            if (p->unk92 == 3) {
                p->unk92 = 4;
                p->unk9C = 0;
                p->unk93 = 1;
            }
            p++;
        }
    }
}
