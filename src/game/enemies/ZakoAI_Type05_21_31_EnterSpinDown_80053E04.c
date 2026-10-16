// ZakoAI_Type05_21_31_EnterSpinDown_80053E04 - verified byte-identical
// ZakoAI types 0x05/0x21/0x31: flags |= 0x1000, state 8 (spin down)
void ZakoAI_Type05_21_31_EnterSpinDown_80053E04(void *z) {
    int *ptr = (int *)z;
    ptr[0x38] = (ptr[0x38] | 0x1000);
    ((char *)z)[0x80] = 8;
}
