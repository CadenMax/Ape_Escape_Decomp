/* func_8008C0E0 - verified byte-identical */
extern char D_800DF858_bumpPtr;

// Returns &D_800DF858_bumpPtr minus the size rounded up to 4 (the address of the bump pointer itself, not its value); Game_ResetActors_80010B50 calls it.
int func_8008C0E0(int arg0) {
    int temp = (arg0 + 3) >> 2;
    temp <<= 2;
    return (int)&D_800DF858_bumpPtr - temp;
}
