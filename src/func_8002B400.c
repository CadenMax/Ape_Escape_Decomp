/* func_8002B400 - verified byte-identical */
void func_8002B400(void *arg0, int arg1) {
    *(char *)((char *)arg0 + 3) = 2;
    if (arg1 != 0) {
        *(int *)((char *)arg0 + 4) = 0xE6000001;
    } else {
        *(int *)((char *)arg0 + 4) = 0xE6000000;
    }
    *(int *)((char *)arg0 + 8) = 0;
}
