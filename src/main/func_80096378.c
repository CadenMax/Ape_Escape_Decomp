/* func_80096378 - verified byte-identical */
extern unsigned char D_800E00F0;

// Returns &D_800E00F0, the save block D_800E00D8_save +0x18 (16 bytes cleared by Save_NewGame).
void *func_80096378(void) {
    return &D_800E00F0;
}
