#include "ctx.h"

typedef struct Unk80084B98 {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 unk10[0x16];
    /* 0x26 */ u8 unk26;
    /* 0x27 */ u8 unk27;
    /* 0x28 */ s16 unk28;
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ s16 unk30;
    /* 0x32 */ s16 unk32;
} Unk80084B98;

extern Unk80084B98 D_800F5440_projectiles[32];

Unk80084B98 *Projectile_Alloc_80084B98(void) {
    s32 i;
    Unk80084B98 *p;

    for (i = 0; i < 0x20; i++) {
        p = &D_800F5440_projectiles[i];
        if (p->unk0 == 0) {
            p->unk4 = 0;
            p->unk1 = 0;
            p->unk2 = 0x80;
            p->unk3 = 0;
            p->unk0 = 3;
            p->unk8 = 0;
            p->unkC = 0;
            p->unk2A = 1;
            p->unk2C = 0x200;
            p->unk30 = 0x40;
            p->unk27 = 0xFF;
            p->unk26 = 0xFF;
            return p;
        }
    }
    return 0;
}
