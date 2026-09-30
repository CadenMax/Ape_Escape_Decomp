/* Zako_IsHitBySpike_80052660 - verified byte-identical */
int Zako_IsHitBySpike_80052660(unsigned char *arg0) {
    return ((*(unsigned int *)(arg0 + 0x50) >> 28) ^ 0xB) < 1;
}
