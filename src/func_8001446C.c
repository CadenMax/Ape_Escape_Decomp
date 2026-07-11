/* func_8001446C - verified byte-identical */
void func_8001446C(void *a0, int a1, void *a2)
{
    asm volatile ("lwc2 $9, 0(%0)" : : "r"(a0));
    asm volatile ("lwc2 $10, 4(%0)" : : "r"(a0));
    asm volatile ("lwc2 $11, 8(%0)" : : "r"(a0));
    asm volatile ("mtc2 %0,$8" : : "r"(a1));
    asm volatile ("nop");
    asm volatile ("cop2 0x980011");
    asm volatile ("swc2 $22, 0(%0)" : : "r"(a2));
}
