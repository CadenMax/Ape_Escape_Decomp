/* func_80090E4C - verified byte-identical */
extern int func_80090E74(void *);

int func_80090E4C(char *a0) {
    *(short *)(a0 + 2) = 0;
    *(short *)(a0 + 6) = 0;
    *(short *)(a0 + 0x16) = 0;
    func_80090E74(a0);
    return 0;
}
