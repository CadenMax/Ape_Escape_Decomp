// These are declared below as this file's shipped code needs them, not from their headers.
// Psy-Q LIBPAD _padWaitRXready, op-for-op twin of main/mini1/mini2.
#define DECLARES_D_80118C64_sioRegs

// Declared as `volatile unsigned short *D_80118C64_sioRegs` (mini3_libpad.h declares `SioRegs *D_80118C64_sioRegs`):
// the shipped code in this file needs it.
extern volatile unsigned short *D_80118C64_sioRegs;

void LibPad_padWaitRXready_80112DF8(void)
{
    unsigned short status;
    do {
        status = D_80118C64_sioRegs[2];
    } while (!(status & 2));
}
