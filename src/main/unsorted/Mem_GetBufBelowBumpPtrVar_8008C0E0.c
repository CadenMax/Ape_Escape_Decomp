// Mem_GetBufBelowBumpPtrVar_8008C0E0 - verified byte-identical
extern char D_800DF858_bumpPtr;

// Returns &D_800DF858_bumpPtr minus the size rounded up to 4 (the address of the bump pointer itself, not its value); Game_ResetActors_80010B50 and DemoRoom_Main_80136000 (bns.0D9000) call it.
int Mem_GetBufBelowBumpPtrVar_8008C0E0(int size) {
    int aligned = (size + 3) >> 2;
    aligned <<= 2;
    return (int)&D_800DF858_bumpPtr - aligned;
}
