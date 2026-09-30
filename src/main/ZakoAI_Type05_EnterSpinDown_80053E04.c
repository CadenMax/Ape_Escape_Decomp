/* ZakoAI_Type05_EnterSpinDown_80053E04 - verified byte-identical */
// ZakoAI type 0x05: flags |= 0x1000, state 8 (spin down)
void ZakoAI_Type05_EnterSpinDown_80053E04(void *arg0) {
    int *ptr = (int *)arg0;
    ptr[0x38] = (ptr[0x38] | 0x1000);
    ((char *)arg0)[0x80] = 8;
}
