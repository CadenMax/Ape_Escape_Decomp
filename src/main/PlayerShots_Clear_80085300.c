/* PlayerShots_Clear_80085300 - verified byte-identical */
extern char D_800BF3C0_playerShots[];

void PlayerShots_Clear_80085300(void) {
    char *e;
    int i;

    i = 3;
    e = &D_800BF3C0_playerShots[0];
    do {
        e[0x12] = 0;
        i--;
        e += 0x1C;
    } while (i >= 0);
}
