/* CaughtTrigger_Init_80090E4C - verified byte-identical */
extern int CaughtTrigger_Update_80090E74(void *);

int CaughtTrigger_Init_80090E4C(char *a0) {
    *(short *)(a0 + 2) = 0;
    *(short *)(a0 + 6) = 0;
    *(short *)(a0 + 0x16) = 0;
    CaughtTrigger_Update_80090E74(a0);
    return 0;
}
