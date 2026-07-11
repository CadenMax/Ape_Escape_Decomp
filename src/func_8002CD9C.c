/* func_8002CD9C - verified byte-identical */
void func_8002CD9C(unsigned char *a0, unsigned char a1, int a2, unsigned char a3) {
    a0[0x37] = a1;
    *(int *)(a0 + 0x2C) = a2;
    a0[0x36] = a3;
}
