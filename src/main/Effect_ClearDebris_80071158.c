/* Effect_ClearDebris_80071158 - verified byte-identical */
extern char D_800BB9E0_debris;

void Effect_ClearDebris_80071158(void) {
    int i;
    char *p;
    char *base;

    i = 0xB;
    base = &D_800BB9E0_debris;
    p = base + 0x2EC;
    do {
        *(p + 0x3C) = 0;
        i += -1;
        p += -0x44;
    } while (i >= 0);
}
