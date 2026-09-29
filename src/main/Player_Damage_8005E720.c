/* Investigation: Archipelago's USA SPIKE_INVINCIBILITY_ADDR (0x8005E748)
 * maps to PAL 0x8005E778, inside this function, not to its entry. The retail
 * instruction is sh v0,0xE8(v1); the randomiser changes its offset to 0xE0.
 * This body subtracts arg0 from the signed halfword at D_800EC2A0_player+0xE8,
 * clamps negative results to zero, then makes a call and writes other state.
 * Archipelago labels the low byte cookieAddress and the next byte
 * instakillAddress. PAL runtime: a Fossil Field enemy hit called this with 1
 * from 0x80067450 (func_80067028), changing this halfword from 5 to 4;
 * the idle controls did not call it. The hit reproduced from a saved scene.
 * This supports a damage role, but not the byte labels or an exclusive role.
 * Function/field names remain provisional; other sources and lethal hits are
 * untested. Pinned references, input-preparation caveat and runtime evidence:
 * docs/function-identification.md#mainfunc_8005e720
 */
#include "ctx.h"

typedef struct {
    u8 pad0[0x812C];
    u16 unk812C;
} Struct800EC410;

typedef struct {
    u8 pad0[0xE8];
    s16 unkE8;
    s16 unkEA;
    u8 padEC[0x4];
    u8 unkF0;
} Struct800EC2A0;

typedef struct {
    u8 pad0[0x14];
    s16 unk14;
    s16 unk16;
} Struct800F4E70;

extern Struct800EC410 D_800EC410;
extern Struct800EC2A0 D_800EC2A0_player;
extern Struct800F4E70 D_800F4E70;

extern void func_8005E45C(s32);

// Takes `arg0` cookies from Spike (the halfword D_800EC388). Traced on an enemy hit
// in PCSX-Redux (docs/function-identification.md), and PlayerAct_Land calls it
// with 1 for fall damage.
void Player_Damage_8005E720(s32 arg0) {
    s32 temp;

    if ((arg0 != 0) && (D_800EC410.unk812C != 0x20) && (D_800EC410.unk812C != 0x1F)) {
        temp = D_800EC2A0_player.unkE8 - arg0;
        if (temp >= 0) {
            D_800EC2A0_player.unkE8 = temp;
        } else {
            D_800EC2A0_player.unkE8 = 0;
        }
        func_8005E45C(1);
        D_800F4E70.unk14 = arg0;
        D_800F4E70.unk16 = 0xC;
        D_800EC2A0_player.unkEA = 0x3C;
        D_800EC2A0_player.unkF0 = 1;
    }
}
