typedef struct {
    unsigned short x;                   // particle position
    unsigned short y;                   // particle position
    unsigned short z;                   // particle position
    unsigned short flags;
} Entry;

extern Entry D_800F4F90_hoopRingGlow[];

// Clears the timers (low 5 bits) of the 40 Dash Hoop ring-glow particles D_800F4F90_hoopRingGlow. Called by Effects_ClearPools_8006AA10 and Gadget_Switch_8007ACC4.
void DashHoop_ClearRingGlow_8006DB28(void)
{
    int count = 39;
    Entry *entry = D_800F4F90_hoopRingGlow;
    do {
        entry->flags &= 0xFFE0;
        entry++;
    } while (--count >= 0);
}
