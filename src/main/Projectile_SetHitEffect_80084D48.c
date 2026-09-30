/* Projectile_SetHitEffect_80084D48 - verified byte-identical */
extern void Projectile_HitEffect_80084CD4();

void Projectile_SetHitEffect_80084D48(char *a0, short a1, char a2, char a3) {
    *(void **)(a0 + 4) = (void *)Projectile_HitEffect_80084CD4;
    *(short *)(a0 + 0x32) = a1;
    *(char *)(a0 + 0x26) = a2;
    *(char *)(a0 + 0x27) = a3;
}
