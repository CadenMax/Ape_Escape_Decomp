#include "ctx.h"

extern u8 D_800B2962_dropTables[][5][5];
extern s16 D_800EC388_playerCookies;
extern u8 D_800B2970_lifeDropCooldown;
extern u8 D_800B2971_itemsSpawningRoom;
extern u8 D_800B2974_dropKinds[];
extern u8 D_800BF3B8_dropTable; // an index into D_800B2962_dropTables, not a table
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern s32 Stage_IsTimed_80097758(void);
extern s32 Items_RollAmmoDrop_8008380C(void);
extern s32 Items_RollLifeDrop_80083860(void);
extern void Items_Spawn_80083914(s32, void *, s32, s32);

void Items_Drop_80083B78(s32 type, void *pos, s32 spawnMode, s32 mode) {
    u8 cum[5];
    s32 count;
    s32 i;
    u8 acc;
    u16 rnd;
    u8 r;
    s32 kind;
    u8 *p;
    u8 *row;
    u8 *q;

    count = 1;

    if (mode == 0) {
        kind = type;

        if (D_800B2971_itemsSpawningRoom == 0 && Stage_IsTimed_80097758() != 0) {
            kind = 3;
        }
    } else {
        acc = 0;

        if (mode == 1) {
            mode = D_800BF3B8_dropTable;
        }

        i = 0;
        q = cum;
        row = D_800B2962_dropTables[mode][0];
        p = row + D_800EC388_playerCookies;

        for (; i < 5; i++) {
            acc = q[i] = acc + *p;
            p += 5;
        }

        kind = 1;
        rnd = D_800AE9D2_rand2 * 5 + 1;
        acc = ((((u32)rnd >> 8) * 25) >> 6) + 1;
        D_800AE9D2_rand2 = rnd;

        for (i = 0; i < 5; i++) {
            if ((u8)acc < cum[i]) {
                kind = D_800B2974_dropKinds[i];
                break;
            }
        }

        if (kind == 7) {
            kind = Items_RollAmmoDrop_8008380C();
        } else if (kind == 2) {
            kind = Items_RollLifeDrop_80083860();
        } else if (kind == 3) {
            count = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 1) + 2;
        }

        if (D_800B2970_lifeDropCooldown != 0) {
            D_800B2970_lifeDropCooldown--;
        }

        if (Stage_IsTimed_80097758() != 0) {
            kind = 3;
            count = 2;
        }
    }

    for (; count > 0; count--) {
        Items_Spawn_80083914(kind, pos, spawnMode, -1);
    }
}
