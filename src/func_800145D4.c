/* func_800145D4 - verified byte-identical */
long func_800145D4(long input) {
    long output;
    __asm__ __volatile__(
        "mtc2 %1, $30\n"
        "nop\n"
        "nop\n"
        "mfc2 %0, $31\n"
        : "=r"(output)
        : "r"(input)
    );
    return output;
}
