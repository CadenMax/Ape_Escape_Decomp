typedef struct {
    unsigned char pad0[0x54];
    unsigned int flags;
    unsigned int field58;
    unsigned short state;
} Scratch;

int func_80065274(void)
{
    Scratch *scratch = (Scratch *)0x1F800000;
    unsigned int result = 0;

    if (scratch->state == 0) {
        result = result < (scratch->flags & 0x200);
    }
    return result;
}
