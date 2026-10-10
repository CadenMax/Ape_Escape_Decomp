// PlayerCond_StickPartial_80065314 - verified byte-identical
// Player condition 17: stick magnitude 1..123 (e.g. 5 -> 3, 7 -> 4).
int PlayerCond_StickPartial_80065314(void) {
    return ((unsigned int)(*(unsigned short *)0x1F800064 - 1)) < 0x7B;
}
