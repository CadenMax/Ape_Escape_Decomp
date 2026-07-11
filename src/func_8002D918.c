/* func_8002D918 - verified byte-identical */
void func_8002D918(char *a0, char a1) {
    a0[0x37] = 0x4C;
    *(char **)(a0 + 0x2C) = a0 + 0x24;
    a0[0x24] = a1;
    a0[0x36] = 1;
}
