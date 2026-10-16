// PlayerCond_StickHard_800652E4 - verified byte-identical
// Player condition 15: left stick magnitude (scratchpad 0x1F800064, leftMag) >= 125. Used by state 3 -> 5 and 4 -> 7 in the loaded player transition table (set 0, read from RAM).
int PlayerCond_StickHard_800652E4(void) {
    return !(*(unsigned short *)0x1F800064 < 0x7D);
}
