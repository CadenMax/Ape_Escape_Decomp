// Unused_CompareToPlusMinus_80014140 - verified byte-identical
// Returns (a1 < -a0) + 2 * (a1 < a0); no callers.
int Unused_CompareToPlusMinus_80014140(int a0, int a1) {
    int v0 = (a1 < -a0);
    if (a1 < a0) v0 += 2;
    return v0;
}
