/* Obj_ContactKind_80039304 - verified byte-identical */
int Obj_ContactKind_80039304(void *obj)
{
    int word = *(int *)((char *)obj + 0x50);
    return (word >> 28) & 0xF;
}
