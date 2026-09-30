/* Obj_ContactKind_80039304 - verified byte-identical */
int Obj_ContactKind_80039304(void *arg0)
{
    int temp = *(int *)((char *)arg0 + 0x50);
    return (temp >> 28) & 0xF;
}
