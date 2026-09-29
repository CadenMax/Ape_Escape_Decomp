#include "ctx.h"

typedef struct {
    u16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[8];
    u16 unk10;
    u16 unk12;
    u8 pad14[2];
    u8 unk16;
    u8 pad17[9];
} Entry;

typedef struct {
    s32 unk0;
    Entry *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
} Unk800E7890;

typedef struct {
    u8 pad0[0x24];
    u16 unk24;
    u8 pad26[6];
    u16 unk2C;
} Unk800EC2A0;

extern Unk800E7890 D_800E7890_zakoCtl;
extern Unk800EC2A0 D_800EC2A0_player;

extern s32 func_80050CD0();
extern void func_800508D8(s32, Entry *, s32);

// Enemy spawn points (list in D_800E7890_zakoCtl+4): each has a remaining count
// (+0x10) and radius (+0x12); when the player is beyond that radius it spawns
// (func_800508D8) and uses one up.
void Zako_RunSpawners_80050B24(void) {
    Entry *e;
    s32 i;
    s16 x;
    s16 z;
    s32 dx;
    s32 dz;
    s32 r;

    e = D_800E7890_zakoCtl.unk4;
    x = D_800EC2A0_player.unk24;
    z = D_800EC2A0_player.unk2C;
    for (i = 0; i < D_800E7890_zakoCtl.unkC; i++) {
        if (e[i].unk16 == 0 && e[i].unk10 != 0) {
            dx = e[i].unk2 - x;
            dz = e[i].unk6 - z;
            if (e[i].unk12 * e[i].unk12 < dx * dx + dz * dz) {
                r = func_80050CD0();
                if (r != 0) {
                    e[i].unk16 = 1;
                    e[i].unk10--;
                    func_800508D8(r, &e[i], i);
                }
            }
        }
    }
}
