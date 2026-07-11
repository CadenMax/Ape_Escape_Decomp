/* func_8002FAF0 - verified byte-identical */
void func_8002FAF0(int a0, int a1) {
    int t0 = a0 << 16;
    int t1 = a1 << 16;
    asm volatile("ctc2 %0,$24\nctc2 %1,$25" : : "r"(t0), "r"(t1));
}
