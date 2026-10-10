// PlayerCond_StickNeutral_800652A4 - verified byte-identical
// Player condition 12: stick class (scratchpad 0x1F80005C) is 0, stick
// neutral. In the loaded player transition table (set 0, read from RAM) state 5 -> 0 uses it.
short PlayerCond_StickNeutral_800652A4(void)
{
    return (*(unsigned short *)0x1F80005C) < 1;
}
