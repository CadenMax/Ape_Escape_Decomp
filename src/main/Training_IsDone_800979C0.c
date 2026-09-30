/* Training_IsDone_800979C0 - verified byte-identical */
extern int D_800DFE8C_trainingDone;

int Training_IsDone_800979C0(int a0) {
    unsigned int t = 1u;
    t <<= a0;
    t &= (unsigned int)D_800DFE8C_trainingDone;
    return t != 0;
}
