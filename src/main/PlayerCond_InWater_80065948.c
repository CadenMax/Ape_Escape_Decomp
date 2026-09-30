/* PlayerCond_InWater_80065948 - verified byte-identical */
extern unsigned short D_800EC3D8_playerArea;

int PlayerCond_InWater_80065948(void) {
    return ((D_800EC3D8_playerArea >> 12) ^ 1) < 1;
}
