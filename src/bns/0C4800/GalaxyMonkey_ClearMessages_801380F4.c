typedef struct {
    short value;
    unsigned char pad2[10];
} Entry;

typedef struct {
    unsigned char pad0[0x14];
    short counter;
    unsigned char pad16[10];
    Entry entries[6];
} State;

extern State D_8013FCC0;

void GalaxyMonkey_ClearMessages_801380F4(void)
{
    State *state = &D_8013FCC0;
    int index;

    state->counter = 0;
    for (index = 5; index >= 0; index--) {
        state->entries[index].value = 0;
    }
}
