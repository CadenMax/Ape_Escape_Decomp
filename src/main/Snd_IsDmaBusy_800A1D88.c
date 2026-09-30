/* Snd_IsDmaBusy_800A1D88 - verified byte-identical */
int Snd_IsDmaBusy_800A1D88(void)
{
    int busy;
    int ret;

    busy = Snd_GetDmaBusy_800A1B04();
    ret = (busy << 16) >> 16;
    return ret;
}
