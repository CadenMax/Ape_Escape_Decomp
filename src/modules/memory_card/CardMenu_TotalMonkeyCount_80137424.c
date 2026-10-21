typedef struct {
    unsigned char field0;
    unsigned char count;
    unsigned char pad2[14];
} Entry;

int CardMenu_TotalMonkeyCount_80137424(void)
{
    int total = 0;
    int index = 0;
    Entry *entry = (Entry *)0x80102400;

    for (index = 0; index < 30; index++) {
        total += entry[index].count;
    }

    return total;
}
