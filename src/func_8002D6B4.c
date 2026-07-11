/* func_8002D6B4 - verified byte-identical */
void func_8002D6B4(void *arg0) {
    char *ptr = (char *)arg0;
    ptr[0x37] = 0x4D;
    ptr[0x36] = 6;
    *(int *)(ptr + 0x2C) = *(int *)(ptr + 0x20);
}
