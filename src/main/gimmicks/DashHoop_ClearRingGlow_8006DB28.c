typedef struct {
    unsigned short x;                   // spark position
    unsigned short y;                   // spark position
    unsigned short z;                   // spark position
    unsigned short flags;
} Entry;

extern Entry D_800F4F90_hoopRingGlow[];

// Clears the timers of the 40 Dash Hoop sparks D_800F4F90_hoopRingGlow. Called by Effects_ClearPools_8006AA10 and Gadget_Switch.
void DashHoop_ClearRingGlow_8006DB28(void)
{
    int count = 39;
    Entry *entry = D_800F4F90_hoopRingGlow;
    do {
        entry->flags &= 0xFFE0;
        entry++;
    } while (--count >= 0);
}
