// Snd_MaxVolume_800A1254 - verified byte-identical
short Snd_MaxVolume_800A1254(short a, short b) {
    if (b < a) {
        return a;
    }

    return b;
}
