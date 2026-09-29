#include "ctx.h"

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
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    Rec recs[1];
} Hdr;

typedef struct {
    u8 unk0[0xA];
    u8 unkA;
    u8 unkB[0xD];
} Struct800BF060;

typedef struct {
    u8 pad[0x812C];
    u16 unk812C;
    u16 unk812E;
    u8 pad8130[0x8250 - 0x8130];
    Hdr *unk8250;
} Struct800EC410;

extern Struct800EC410 D_800EC410;
extern Struct800BF060 D_800BF060_items[];
extern u8 D_800BF398[];
extern u32 D_800BF378_itemsCollected[];
extern char D_800A6240[];
extern u8 D_800B2970;
extern u8 D_800B2971;
extern u8 D_800B2972;
extern u8 D_800BF375;
extern u8 D_800BF3B8;
extern u8 D_800B29E0[];

extern s32 Level_FirstRoom_8009772C(s32);
extern void func_800A3800(char *);
extern s32 Save_RoomCoinTaken_800849D4(s32);
extern void func_80083914(s32, Vec3s16 *, s32, s32);

// Spawns the room's pickups (the developers' "item.c") from its item file
// D_800EC410+0x8250, whose header must read ".I" "TM". Items whose bit is set in
// D_800BF378_itemsCollected[sight_idx] are skipped. "sight_idx" (their error text:
// "item.c: sight_idx overflow") is the room's index within its level, room id -
// Level_FirstRoom_8009772C(level), and must be < 8.
void Items_SpawnRoom_80083540(void) {
    Vec3s16 sp10;
    Hdr *h;
    Rec *rec;
    s32 i;
    s32 idx;
    u32 bits;

    h = D_800EC410.unk8250;
    rec = h->recs;
    for (i = 0x1F; i >= 0; i--) {
        D_800BF060_items[i].unkA = 0;
        D_800BF398[i] = 0;
    }
    if (D_800EC410.unk8250 == (Hdr *)0x80154000) {
        return;
    }
    if (h->unk0 != 0x492E) {
        return;
    }
    if (h->unk2 != 0x4D54) {
        return;
    }
    *(u8 *)h = 0x78;
    idx = D_800EC410.unk812E - Level_FirstRoom_8009772C(D_800EC410.unk812C);
    if (idx >= 8) {
        func_800A3800(D_800A6240);
        idx = 0;
    }
    bits = D_800BF378_itemsCollected[idx];
    D_800B2971 = 1;
    for (i = 0; i < h->unk4; i++, rec++) {
        if (rec->type == 0xFF) {
            break;
        }
        sp10.x = rec->x;
        sp10.y = rec->y;
        sp10.z = rec->z;
        if (!(bits & 1)) {
            if (rec->type == 4) {
                if (Save_RoomCoinTaken_800849D4(D_800EC410.unk812E) == 0) {
                    func_80083914(4, &sp10, 0, i);
                    D_800BF398[i] = 1;
                }
            } else {
                func_80083914(rec->type, &sp10, 0, i);
                D_800BF398[i] = 1;
            }
        }
        bits >>= 1;
    }
    D_800BF3B8 = D_800B29E0[D_800EC410.unk812C];
    if (D_800BF3B8 >= 5) {
        D_800BF3B8 = 4;
    }
    D_800B2970 = 3;
    D_800B2972 = 0;
    D_800BF375 = 0;
    D_800B2971 = 0;
}
