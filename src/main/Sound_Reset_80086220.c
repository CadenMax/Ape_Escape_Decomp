/* Sound_Reset_80086220 - verified byte-identical */
int Sound_Reset_80086220(void)
{
    Sound_ClearLoops_8008826C();
    Sound_StopSEResetVolume_80086248();
    return 0;
}
