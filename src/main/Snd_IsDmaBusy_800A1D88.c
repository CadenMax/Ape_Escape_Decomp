/* Snd_IsDmaBusy_800A1D88 - verified byte-identical */
int Snd_IsDmaBusy_800A1D88(void)
{
    int var_10;
    int var_14;

    var_10 = Snd_GetDmaBusy_800A1B04();
    var_14 = (var_10 << 16) >> 16;
    return var_14;
}
