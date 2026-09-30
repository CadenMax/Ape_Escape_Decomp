/* PlayerCond_RightStickHard_800652FC - verified byte-identical */
int PlayerCond_RightStickHard_800652FC(void) {
    return *(unsigned short *)0x1F800066 >= 0x7D;
}
