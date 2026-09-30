/* Sound_GetStartedBGMSeq_800864F0 - verified byte-identical */
extern short D_800BF746_soundStartedBgm;

// Returns D_800BF746_soundStartedBgm (sound +0x16): the BGM sequence handle Sound_StartBGM recorded, -1 after Sound_StopAndUnload.
short Sound_GetStartedBGMSeq_800864F0(void)
{
    return D_800BF746_soundStartedBgm;
}
