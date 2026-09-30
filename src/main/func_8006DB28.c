typedef struct {
    unsigned short field0;
    unsigned short field2;
    unsigned short field4;
    unsigned short flags;
} Entry;

extern Entry D_800F4F90[];

// // Clears the low 5 flag bits of the 40 entries of D_800F4F90. Called by func_8006AA10 and Gadget_Switch.
void func_8006DB28(void)
{
    int count = 39;
    Entry *entry = D_800F4F90;
    do {
        entry->flags &= 0xFFE0;
        entry++;
    } while (--count >= 0);
}
