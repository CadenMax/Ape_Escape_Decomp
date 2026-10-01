typedef struct {
    unsigned short field0;
    unsigned short field2;
    unsigned short field4;
    unsigned short flags;
} Entry;

extern Entry D_800F4F90_hoopSparks[];

// Clears the timers of the 40 Dash Hoop sparks D_800F4F90_hoopSparks. Called by Effects_ClearPools_8006AA10 and Gadget_Switch.
void DashHoop_ClearSparks_8006DB28(void)
{
    int count = 39;
    Entry *entry = D_800F4F90_hoopSparks;
    do {
        entry->flags &= 0xFFE0;
        entry++;
    } while (--count >= 0);
}
