// PlayerCond_StickPartial_80065314 - verified byte-identical
// Player condition 17: left stick magnitude (scratchpad 0x1F800064, leftMag) 1..123. Used by state 5 -> 3 and 7 -> 4 in the loaded player transition table (set 0, read from RAM).
int PlayerCond_StickPartial_80065314(void) {
    return ((unsigned int)(*(unsigned short *)0x1F800064 - 1)) < 0x7B;
}
