/* DebugMenu_SetCallback_8007D2FC - verified byte-identical */
void DebugMenu_SetCallback_8007D2FC(void *a0, int a1)
{
    *(int *)((char *)a0 + 0xC) = a1;
}
