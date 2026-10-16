// Sound_GetStartedBGMSeq_800864F0 - verified byte-identical
extern short D_800BF746_soundStartedBgm;

// Returns D_800BF746_soundStartedBgm (sound +0x16): the BGM sequence handle Sound_StartBGM recorded, -1 after Sound_Init, Sound_Shutdown, Sound_LoadBank(2), Sound_FadeOutBGM or Sound_StopAndUnload modes 0/1/3 (mode 2 keeps it). Only caller Mechanism_AmbientSEInit_80143A1C (bns.0A3000, Specter Land rooms 0x4E, 0x50, 0x52, 0x54 and 0x55).
short Sound_GetStartedBGMSeq_800864F0(void)
{
    return D_800BF746_soundStartedBgm;
}
