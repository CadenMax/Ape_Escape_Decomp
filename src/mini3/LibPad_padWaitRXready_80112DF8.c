extern volatile unsigned short *D_80118C64;

// Psy-Q LIBPAD _padWaitRXready, op-for-op twin of main/mini1/mini2.
void LibPad_padWaitRXready_80112DF8(void)
{
    unsigned short status;
    do {
        status = D_80118C64[2];
    } while (!(status & 2));
}
