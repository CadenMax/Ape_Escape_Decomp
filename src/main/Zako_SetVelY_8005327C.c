/* Zako_SetVelY_8005327C - verified byte-identical */
void Zako_SetVelY_8005327C(void *z, unsigned short vy) {
    *(unsigned short *)((char *)z + 0x96) = vy;
}
