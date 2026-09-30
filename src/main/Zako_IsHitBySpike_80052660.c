/* Zako_IsHitBySpike_80052660 - verified byte-identical */
int Zako_IsHitBySpike_80052660(unsigned char *z) {
    return ((*(unsigned int *)(z + 0x50) >> 28) ^ 0xB) < 1;
}
