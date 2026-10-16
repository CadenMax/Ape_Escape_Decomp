// DebugMenu_SoundTestPlay_8005CA34 - verified byte-identical
// Menu callback: the new value arrives in a0 (DebugMenu_Run calls cb(v)) and passes through untouched as Sound_PlaySE's id.
int DebugMenu_SoundTestPlay_8005CA34(void)
{
    Sound_PlaySE_800878D0();
    return 0;
}
