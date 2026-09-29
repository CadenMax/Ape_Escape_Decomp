/* PlayerCond_StickNeutral_800652A4 - verified byte-identical */
// Player condition 12: stick class (scratchpad 0x1F80005C) is 0, stick
// neutral. Running (state 5) returns to idle (0) on it.
short PlayerCond_StickNeutral_800652A4(void)
{
    return (*(unsigned short *)0x1F80005C) < 1;
}
