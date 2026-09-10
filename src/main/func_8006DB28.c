typedef struct {
    unsigned short field0;
    unsigned short field2;
    unsigned short field4;
    unsigned short flags;
} Entry;

extern Entry D_800F4F90[];

void func_8006DB28(void)
{
    int count = 39;
    Entry *entry = D_800F4F90;
    do {
        entry->flags &= 0xFFE0;
        entry++;
    } while (--count >= 0);
}
