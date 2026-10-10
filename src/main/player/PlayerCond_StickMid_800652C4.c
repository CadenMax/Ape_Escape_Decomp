// PlayerCond_StickMid_800652C4 - verified byte-identical
// Player condition 13: stick class bit 4, a medium tilt (0 -> 3, 1 -> 4, 2 -> 3; Dash Hoop 0x8C -> 3).
short PlayerCond_StickMid_800652C4(void)
{
    return (*(unsigned short *)0x1F80005C) & 0x4;
}
