typedef struct {
    unsigned char pad0[0x54];
    unsigned int flags;
    unsigned int field58;
    unsigned short state;
} Scratch;

int PlayerCond_NoMoveInput_80064F58(void)
{
    Scratch *scratch = (Scratch *)0x1F800000;
    unsigned int result = 0;
    unsigned int flags;

    if (scratch->state == 0) {
        flags = scratch->flags;
        flags &= 0x20A;
        result = flags < 1;
    }

    return result;
}
