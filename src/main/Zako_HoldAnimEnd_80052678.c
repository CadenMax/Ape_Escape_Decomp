/* Zako_HoldAnimEnd_80052678 - verified byte-identical */
void Zako_HoldAnimEnd_80052678(void *arg0) {
    unsigned char *self = (unsigned char *)arg0;
    unsigned int idx = *(unsigned char *)(self + 0x7F);
    unsigned char *tbl = *(unsigned char **)(self + 0x88);
    unsigned short target = *(unsigned short *)(tbl + idx * 4 + 2);
    if (*(unsigned short *)(self + 0x5C) == target) {
        *(unsigned short *)(self + 0x5C) = target - 1;
    }
}
