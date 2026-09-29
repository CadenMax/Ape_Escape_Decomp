extern unsigned char *D_800B4DC8_curMonkey;

int func_80033C54(void)
{
    int result = 0;
    int state = D_800B4DC8_curMonkey[0x78];

    if (state == 4 || state == 0x2C || state == 0x2D ||
        state == 0x2E || state == 0x31) {
        result = 1;
    }
    return result;
}
