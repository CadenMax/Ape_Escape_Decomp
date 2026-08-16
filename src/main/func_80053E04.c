/* func_80053E04 - verified byte-identical */
void func_80053E04(void *arg0) {
    int *ptr = (int *)arg0;
    ptr[0x38] = (ptr[0x38] | 0x1000);
    ((char *)arg0)[0x80] = 8;
}
