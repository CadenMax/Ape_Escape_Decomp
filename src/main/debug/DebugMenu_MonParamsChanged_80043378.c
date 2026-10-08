// DebugMenu_MonParamsChanged_80043378 - verified byte-identical
// Menu callback: the new value arrives in a0 (DebugMenu_Run calls cb(v)) and passes through untouched as SetupMonParams' idx.
int DebugMenu_MonParamsChanged_80043378(void)
{
    DebugMenu_SetupMonParams_80043110();
    return 1;
}
