/* Zako_ClampAnimFrame_800570F4 - verified byte-identical */
void Zako_ClampAnimFrame_800570F4(void *a0, int a1) {
    if ((int)*(unsigned short *)((char *)a0 + 0x5C) >= a1) {
        *(short *)((char *)a0 + 0x5C) = (short)(a1 - 1);
    }
}
