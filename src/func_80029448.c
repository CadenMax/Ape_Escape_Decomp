/* func_80029448 - verified byte-identical */
extern struct { char pad[0x38]; int (*fn)(void); } *D_800A8918;

int func_80029448(void) {
    return (unsigned)D_800A8918->fn() >> 31;
}
