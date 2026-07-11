/* func_800143E0 - verified byte-identical */
void func_800143E0(void *a0, void *a1)
{
    asm volatile ("lwc2 $9, 0(%0)" : : "r"(a0));
    asm volatile ("lwc2 $10, 4(%0)" : : "r"(a0));
    asm volatile ("lwc2 $11, 8(%0)" : : "r"(a0));
    asm volatile ("nop");
    asm volatile ("cop2 0x4DA412");
    asm volatile ("swc2 $9, 0(%0)" : : "r"(a1));
    asm volatile ("swc2 $10, 4(%0)" : : "r"(a1));
    asm volatile ("swc2 $11, 8(%0)" : : "r"(a1));
}
