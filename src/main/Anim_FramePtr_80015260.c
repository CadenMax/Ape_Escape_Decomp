/* Anim_FramePtr_80015260 - verified byte-identical */
int *Anim_FramePtr_80015260(void **a0, int i) {
    unsigned short *p = a0[0];
    return (int *)a0[6] + (p[2] + 2) * i;
}
