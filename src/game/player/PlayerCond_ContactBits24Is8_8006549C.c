// PlayerCond_ContactBits24Is8_8006549C - verified byte-identical
extern unsigned char D_800EC2F3_playerContactByte3;

// Player condition 22: contact byte 3 (D_800EC2F3_playerContactByte3 = player +0x53) low nibble == 8. State 0x27 -> 0x28 on it, 0x28 -> 0 and 0x2A -> 0 on its negation.
int PlayerCond_ContactBits24Is8_8006549C(void) {
    return ((D_800EC2F3_playerContactByte3 & 0xF) ^ 0x8) < 1;
}
