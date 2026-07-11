/* func_8002BAC0 - verified byte-identical */
void func_8002BAC0(void *arg0) {
    if (*(unsigned char *)((char *)arg0 + 0x49) != 0) {
        char *var_v1 = (char *)arg0 + 0x5D;
        int var_a1 = 0xFF;
        int var_v0 = 5;
        *(unsigned char *)((char *)arg0 + 0x49) = 0;
        *(unsigned char *)((char *)arg0 + 0x46) = 0;
        *(unsigned short *)((char *)arg0 + 0xE6) = 0;
        *(unsigned int *)((char *)arg0 + 0x14) = 0;
        *(unsigned int *)((char *)arg0 + 0x18) = 0;
        *(unsigned char *)((char *)arg0 + 0xE3) = 0;
        *(unsigned char *)((char *)arg0 + 0xE4) = 0;
        *(unsigned short *)((char *)arg0 + 0xE6) = 0;
        *(unsigned char *)((char *)arg0 + 0xE9) = 0;
        *(unsigned char *)((char *)arg0 + 0xEA) = 0;
        *(unsigned int *)((char *)arg0 + 0x0) = 0;
        *(unsigned int *)((char *)arg0 + 0x4) = 0;
        *(unsigned int *)((char *)arg0 + 0x8) = 0;
        do {
            *(unsigned char *)var_v1 = var_a1;
            var_v0 -= 1;
            var_v1 += 1;
        } while (var_v0 >= 0);
    }
}
