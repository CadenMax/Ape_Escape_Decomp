#include "ctx.h"
#include "game.h"

typedef struct {
    s16 x, y, z;
} Vec3s16;

typedef struct {
    u16 type;
    s16 x;
    s16 y;
    s16 z;
    u8 pad8[8];
} Rec;

typedef struct {
    u16 magic0;                         // ".I" (0x492E) of the ".ITM" header
    u16 magic1;                         // "TM" (0x4D54)
    u16 count;                          // records that follow
    u16 unk6;
    Rec recs[1];
} Hdr;

typedef struct {
    u8 unk0[0xA];
    u8 type;                            // item type; 0 = free slot
    u8 unkB[0xD];
} Struct800BF060;

extern Game D_800EC410_game;
extern Struct800BF060 D_800BF060_items[];
extern u8 D_800BF398_itemFromRoom[];
extern u32 D_800BF378_itemsCollected[];
extern char D_800A6240_strItemSightOverflow[];
extern u8 D_800B2970_lifeDropCooldown;
extern u8 D_800B2971_itemsSpawningRoom;
extern u8 D_800B2972_coinRiseTimer;
extern u8 D_800BF375;
extern u8 D_800BF3B8_dropTable;
extern u8 D_800B29E0_levelDropTable[];

extern s32 Level_FirstRoom_8009772C(s32);
extern void func_800A3800(char *);
extern s32 Save_RoomCoinTaken_800849D4(s32);
extern void Items_Spawn_80083914(s32, Vec3s16 *, s32, s32);

// Spawns the room's pickups (the developers' "item.c") from its item file
// D_800EC410_game+0x8250, whose header must read ".I" "TM". Items whose bit is set in
// D_800BF378_itemsCollected[sight_idx] are skipped. "sight_idx" (their error text:
// "item.c: sight_idx overflow") is the room's index within its level, room id -
// Level_FirstRoom_8009772C(level), and must be < 8.
void Items_SpawnRoom_80083540(void) {
    Vec3s16 pos;
    Hdr *h;
    Rec *rec;
    s32 i;
    s32 idx;
    u32 bits;

    h = D_800EC410_game.itemData;
    rec = h->recs;
    for (i = 0x1F; i >= 0; i--) {
        D_800BF060_items[i].type = 0;
        D_800BF398_itemFromRoom[i] = 0;
    }
    if (D_800EC410_game.itemData == (Hdr *)0x80154000) {
        return;
    }
    if (h->magic0 != 0x492E) {
        return;
    }
    if (h->magic1 != 0x4D54) {
        return;
    }
    *(u8 *)h = 0x78;
    idx = D_800EC410_game.room - Level_FirstRoom_8009772C(D_800EC410_game.level);
    if (idx >= 8) {
        func_800A3800(D_800A6240_strItemSightOverflow);
        idx = 0;
    }
    bits = D_800BF378_itemsCollected[idx];
    D_800B2971_itemsSpawningRoom = 1;
    for (i = 0; i < h->count; i++, rec++) {
        if (rec->type == 0xFF) {
            break;
        }
        pos.x = rec->x;
        pos.y = rec->y;
        pos.z = rec->z;
        if (!(bits & 1)) {
            if (rec->type == 4) {
                if (Save_RoomCoinTaken_800849D4(D_800EC410_game.room) == 0) {
                    Items_Spawn_80083914(4, &pos, 0, i);
                    D_800BF398_itemFromRoom[i] = 1;
                }
            } else {
                Items_Spawn_80083914(rec->type, &pos, 0, i);
                D_800BF398_itemFromRoom[i] = 1;
            }
        }
        bits >>= 1;
    }
    D_800BF3B8_dropTable = D_800B29E0_levelDropTable[D_800EC410_game.level];
    if (D_800BF3B8_dropTable >= 5) {
        D_800BF3B8_dropTable = 4;
    }
    D_800B2970_lifeDropCooldown = 3;
    D_800B2972_coinRiseTimer = 0;
    D_800BF375 = 0;
    D_800B2971_itemsSpawningRoom = 0;
}
