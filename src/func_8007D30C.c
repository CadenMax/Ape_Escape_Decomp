/* func_8007D30C - verified byte-identical */
int func_8007D30C(unsigned char *str) {
    unsigned char *p = str;
    if (*str == 0x60) {
        str += 2;
    }
    while (*p++ != 0) {}
    return p - str;
}
