/* func_80033C00 - verified byte-identical */
extern unsigned char *D_800B4DC8_curMonkey;

int func_80033C00(void) {
    return (unsigned int)(D_800B4DC8_curMonkey[0x78] - 0x32) < 3;
}
