/* func_80014500 - verified byte-identical */
long func_80014500(long sz0, long sz1, long sz2, long sz3) {
    long otz;
    asm volatile ("mtc2 %0,$16" : : "r"(sz0));
    asm volatile ("mtc2 %0,$17" : : "r"(sz1));
    asm volatile ("mtc2 %0,$18" : : "r"(sz2));
    asm volatile ("mtc2 %0,$19" : : "r"(sz3));
    asm volatile ("nop");
    asm volatile ("cop2 0x168002e");
    asm volatile ("mfc2 %0,$7" : "=r"(otz));
    return otz;
}
