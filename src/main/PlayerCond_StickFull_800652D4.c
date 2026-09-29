/* PlayerCond_StickFull_800652D4 - verified byte-identical */
// Player condition 14: stick class bit 8, stick pushed fully. Idle (0) starts
// running (5) on it (seen in PCSX-Redux).
short PlayerCond_StickFull_800652D4(void)
{
    return (*(unsigned short *)0x1F80005C) & 0x8;
}
