// PlayerCond_StickHard_800652E4 - verified byte-identical
// Player condition 15: stick magnitude (scratchpad 0x1F800064) >= 125 (e.g. 3 -> 5, 4 -> 7).
int PlayerCond_StickHard_800652E4(void) {
    return !(*(unsigned short *)0x1F800064 < 0x7D);
}
