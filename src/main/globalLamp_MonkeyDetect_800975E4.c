/* Name taken verbatim from the Archipelago randomiser's labels for the two
 * addresses it patches inside this function: globalLamp_MonkeyDetect1/2, at
 * +92 and +96. PROVISIONAL -- third-party naming, kept until this is hand
 * reverse-engineered and confirmed.
 *
 * A Monkey Lamp is a real Ape Escape mechanic: a light that opens a door once
 * enough monkeys are caught in a level. Eight levels have one (Crabby Beach,
 * Dark Ruins, Crumbling Castle, City Park, Specter's Factory, TV Tower lobby
 * and tank, Monkey Madness).
 *
 * What the body demonstrably does, independent of the name: loops every room
 * in the level (D_800EC410.unk8130) x 8 monkey slots and counts those whose
 * status byte satisfies (u32)(status - 2) < 2, i.e. status 2 or 3. The
 * randomiser's caughtStatus enum is Unloaded=0, OutOfRender=1, PrevCaught=2,
 * Caught=3, Uncaught=4 -- so the test selects exactly PrevCaught and Caught.
 */
#include "ctx.h"

typedef struct {
    u8 unk0[0x7A];
    u8 unk7A;
    u8 unk7B[0x1D5];
} Unk55C0;

typedef struct {
    u8 unk0[0x812E];
    u16 unk812E;
    u16 unk8130;
} UnkEC410;

extern Unk55C0 D_800E55C0_monkeys[8];
extern UnkEC410 D_800EC410;
extern s32 Level_FirstRoom_8009772C(s32);
extern s32 Room_Level_80010CC0(s32);
extern u8 *func_80097F68(s32, s32 *);

s32 globalLamp_MonkeyDetect_800975E4(void) {
    s32 sp10[2];
    s32 count;
    s32 i;
    s32 j;
    s32 base;
    u8 *p;

    count = 0;
    base = Level_FirstRoom_8009772C(Room_Level_80010CC0(D_800EC410.unk812E));
    for (i = 0; i < (s32) D_800EC410.unk8130; i++) {
        if (D_800EC410.unk812E == base + i) {
            for (j = 0; j < 8; j++) {
                if ((u32) (D_800E55C0_monkeys[j].unk7A - 2) < 2U) {
                    count++;
                }
            }
        } else {
            p = func_80097F68(base + i, sp10);
            for (j = 0; j < 8; j++) {
                if ((u32) (p[j] - 2) < 2U) {
                    count++;
                }
            }
        }
    }
    return count;
}
