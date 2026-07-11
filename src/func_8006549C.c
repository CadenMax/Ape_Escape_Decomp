/* func_8006549C - verified byte-identical */
extern unsigned char D_800EC2F3;

int func_8006549C(void) {
    return ((D_800EC2F3 & 0xF) ^ 0x8) < 1;
}
