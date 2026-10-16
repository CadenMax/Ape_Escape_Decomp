// Returns bits 28-31 of the word at obj+0x50 (the contact word of a collision object, include/collision.h).
int Obj_ContactKind_80039304(void *obj)
{
    int word = *(int *)((char *)obj + 0x50);
    return (word >> 28) & 0xF;
}
