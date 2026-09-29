extern unsigned char *D_800B4DC8_curMonkey;

int func_80033CA0(void)
{
    int result = 0;
    int state = D_800B4DC8_curMonkey[0x78];

    if (state == 0x40 || state == 5 || state == 0x41 ||
        state == 0x25 || state == 6) {
        result = 1;
    }
    return result;
}
