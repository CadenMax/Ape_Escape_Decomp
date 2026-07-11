/* func_8002D958 - verified byte-identical */
void func_8002D958(char *a0, char a1) {
    a0[0x37] = 0x47;
    *(char **)(a0 + 0x2C) = a0 + 0x24;
    a0[0x24] = a1;
    a0[0x36] = 1;
}
