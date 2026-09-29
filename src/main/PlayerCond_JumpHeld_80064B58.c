/* PlayerCond_JumpHeld_80064B58 - verified byte-identical */
// Player condition 25: R1 or R2 held (held buttons at scratchpad 0x1F800054, mask 0xA).
int PlayerCond_JumpHeld_80064B58(void)
{
    int temp;
    
    temp = *(int *)0x1F800054;
    return temp & 0xA;
}
