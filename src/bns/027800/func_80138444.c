#include "ctx.h"

typedef struct {
    u8 unk0[0x12C];
    s16 roomIds[24];
} Blob;

typedef struct {
    u8 unk0[0xE];
    volatile u16 unkE;
} Pad;

extern u8 D_801398F4[];
extern Blob D_80138A00_eraTable[];

extern s32 func_80010CC0(s32);
extern void func_80097DEC(s32, Pad *);
extern s32 func_80096590(s32);
extern s32 func_80098090(s32);

/* Decides whether the level gets the second badge (drawn above the first).
 * func_80010CC0 maps a room id to what looks like a 1-based level number:
 * the special cases 7 and 14 are "Buzz Attack Part 1/2" in the level-name
 * list, which test a flag bit instead. Other levels compare func_80098090(id)
 * with a count func_80097DEC wrote to the scratchpad. Guess: "all monkeys
 * caught"; unverified. */
s32 func_80138444(s32 arg0, s32 arg1) {
    s32 id;

    id = func_80010CC0(D_80138A00_eraTable[arg0].roomIds[D_801398F4[(arg1 * 2) + (arg0 * 9) + 1]]);
    func_80097DEC(id, (Pad *)0x1F800000);
    switch (id) {
    case 7:
        return func_80096590(0x13) & 0x10;
    case 14:
        return func_80096590(0x24) & 0x10;
    case 30:
        return 0;
    default:
        return func_80098090(id) == (s16)((Pad *)0x1F800000)->unkE;
    }
}
