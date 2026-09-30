/* PlayerShots_Clear_80085300 - verified byte-identical */
extern char D_800BF3C0_playerShots[];

void PlayerShots_Clear_80085300(void) {
    char *var_v0;
    int var_v1;

    var_v1 = 3;
    var_v0 = &D_800BF3C0_playerShots[0];
    do {
        var_v0[0x12] = 0;
        var_v1--;
        var_v0 += 0x1C;
    } while (var_v1 >= 0);
}
