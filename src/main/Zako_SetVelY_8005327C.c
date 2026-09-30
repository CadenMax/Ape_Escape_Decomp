/* Zako_SetVelY_8005327C - verified byte-identical */
void Zako_SetVelY_8005327C(void *arg0, unsigned short arg1) {
    *(unsigned short *)((char *)arg0 + 0x96) = arg1;
}
