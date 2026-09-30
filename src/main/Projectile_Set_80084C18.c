/* Projectile_Set_80084C18 - verified byte-identical */
void Projectile_Set_80084C18(unsigned char *a0, int a1, unsigned short *a2, unsigned char a3) {
    a0[1] = a3;
    *(int *)(a0 + 0x10) = a1;
    *(unsigned short *)(a0 + 0x1C) = a2[0];
    *(unsigned short *)(a0 + 0x1E) = a2[1];
    *(unsigned short *)(a0 + 0x20) = a2[2];
}
