// PlayerCond_ContactBits24Not8_800654B8 - verified byte-identical
extern unsigned char D_800EC2F3_playerContactByte3;

// Player condition 23: contact byte 3 low nibble != 8. State 0x27 -> 0x29.
int PlayerCond_ContactBits24Not8_800654B8(void) {
    return ((D_800EC2F3_playerContactByte3 & 0xF) ^ 0x8) != 0;
}
