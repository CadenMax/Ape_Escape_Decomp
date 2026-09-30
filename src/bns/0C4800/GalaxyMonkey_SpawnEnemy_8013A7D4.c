#include "ctx.h"

typedef struct {
    s32 unk00;
    u8 unk04[0x24];
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    u8 unk3C[0x16];
    s16 unk52;
    u8 unk54[0x10];
    s32 unk64;
    u8 unk68[0x10];
} Entry;

extern s32 D_8013F424;
extern s32 D_8013F430_level;
extern Entry D_8013F458_enemies[];
extern u8 D_8013FEA0[];
extern void GalaxyMonkey_CopyWords_8013A7A0(void *dst, void *src, s32 len);

s32 GalaxyMonkey_SpawnEnemy_8013A7D4(s32 type, s16 *pos) {
    s32 i;
    Entry *e;
    s32 n;
    s32 speed;

    e = D_8013F458_enemies;
    n = (D_8013F430_level / 10) + 2;
    if (n > 0x10) {
        n = 0x10;
    }
    for (i = 0; i < n; i++, e++) {
        if (e->unk00 == 0) {
            GalaxyMonkey_CopyWords_8013A7A0(&e->unk04, &D_8013FEA0[type * 0x74], 0x74);
            speed = 0xA40;
            e->unk28 = pos[0];
            e->unk2C = pos[1];
            e->unk30 = speed;
            e->unk34 = 0;
            e->unk38 = 0;
            e->unk64 = D_8013F424;
            e->unk00 = type + 1;
            e->unk52 = i & 1;
            return 0;
        }
    }
    return 1;
}
