typedef struct {
    unsigned char pad0[0x54];
    unsigned int flags;
    unsigned int field58;
    unsigned short state;
} Scratch;

// Player condition 11: L3 (0x200) held while the stick class (scratchpad +0x5C) is 0. The shared
// list uses it from standing (0 -> 0x10, take cover), under cover (0x11 leaves to 0x12 when it
// fails, 0x12 -> 0x10 when it holds) and in the air (-> 0x15, hip drop; also the Propeller's 0x84);
// never from the swim states. The game's help text gives
// L3 all three uses: take cover (PAL .bin 0x29F457), Hip Drop Attack (0x2BC92D) and, in water,
// dive (0x29FD7B).
int PlayerCond_L3Held_80065274(void)
{
    Scratch *scratch = (Scratch *)0x1F800000;
    unsigned int result = 0;

    if (scratch->state == 0) {
        result = result < (scratch->flags & 0x200);
    }

    return result;
}
