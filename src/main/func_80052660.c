/* func_80052660 - verified byte-identical */
int func_80052660(unsigned char *arg0) {
    return ((*(unsigned int *)(arg0 + 0x50) >> 28) ^ 0xB) < 1;
}
