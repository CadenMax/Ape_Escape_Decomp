/* func_80031600 - verified byte-identical */
void func_80031600(int a0, int a1, int a2) {
    a0 <<= 4;
    a1 <<= 4;
    a2 <<= 4;
    asm volatile("ctc2 %0,$13" : : "r"(a0));
    asm volatile("ctc2 %0,$14" : : "r"(a1));
    asm volatile("ctc2 %0,$15" : : "r"(a2));
}
