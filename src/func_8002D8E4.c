/* func_8002D8E4 - verified byte-identical */
void func_8002D8E4(unsigned char *a0, unsigned char a1) {
    a0[0x37] = 0x43;
    *(unsigned char **)(a0 + 0x2C) = a0 + 0x24;
    a0[0x24] = a1;
    a0[0x36] = 1;
}
