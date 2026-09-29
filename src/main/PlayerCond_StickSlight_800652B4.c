/* PlayerCond_StickSlight_800652B4 - verified byte-identical */
// Player condition 55: stick class (0x1F80005C) bit 2, a light tilt. Idle (0)
// goes to state 2 on it (a half tilt did so in PCSX-Redux).
int PlayerCond_StickSlight_800652B4(void) {
    return *(unsigned short *)0x1F80005C & 2;
}
