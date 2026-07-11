/* func_8002CD90 - verified byte-identical */
void func_8002CD90(void *a0, int a1, unsigned char a2) {
    *(int *)((char *)a0 + 0x28) = a1;
    *((char *)a0 + 0x34) = a2;
}
