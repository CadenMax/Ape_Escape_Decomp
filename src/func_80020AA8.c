/* func_80020AA8 - verified byte-identical */
void func_80020AA8(void) {
    asm volatile("ctc2 %0,$26" : : "r"(0x148));
    asm volatile("ctc2 %0,$30" : : "r"(0x100));
    asm volatile("ctc2 %0,$29" : : "r"(0x155));
}
