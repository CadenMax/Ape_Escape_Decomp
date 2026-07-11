/* func_8002BF9C - verified byte-identical */
extern char D_800B88F0[];

char *func_8002BF9C(int a0) {
    char *v0 = D_800B88F0;
    if (a0 & 0xF0) {
        v0 += 0xF0;
    }
    return v0;
}
