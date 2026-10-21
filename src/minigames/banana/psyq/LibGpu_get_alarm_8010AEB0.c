#include "ctx.h"

extern volatile s32 *D_80116550_gpuStatus;
extern volatile s32 *D_80116554_gpuDmaMadr;
extern volatile s32 *D_8011655C_gpuDmaChcr;
extern volatile s32 *D_8011656C_dmaDpcr;
extern volatile s32 D_80116570_queueIn;
extern volatile s32 D_80116574_queueOut;
extern s32 D_80116580_i_mask_save;
extern s32 D_80116584_gpuTimeout;
extern volatile s32 D_80116588_gpuTimeoutCount;
extern char D_80100474_gpuTimeoutFmt[];
extern s32 VSync(s32);
extern void printf(char *, ...);
extern s32 SetIntrMask(s32);

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_28E4: GPU timeout check: prints 'GPU timeout:que=%d,stat=...' empties the queue, rewrites GPU DMA CHCR (0x401, start bit clear) and sends GP1 0x02 (ack IRQ) and GP1 0x01 (reset command buffer), returns -1; else 0.
s32 LibGpu_get_alarm_8010AEB0(void) {
    if (D_80116584_gpuTimeout < VSync(-1) || D_80116588_gpuTimeoutCount++ > 0xF0000) {
        *D_80116550_gpuStatus;
        printf(D_80100474_gpuTimeoutFmt, (D_80116570_queueIn - D_80116574_queueOut) & 0x3F, *D_80116550_gpuStatus, *D_8011655C_gpuDmaChcr, *D_80116554_gpuDmaMadr);
        D_80116580_i_mask_save = SetIntrMask(0);
        D_80116574_queueOut = 0;
        D_80116570_queueIn = D_80116574_queueOut;
        *D_8011655C_gpuDmaChcr = 0x401;
        *D_8011656C_dmaDpcr |= 0x800;
        *D_80116550_gpuStatus = 0x2000000;
        *D_80116550_gpuStatus = 0x1000000;
        SetIntrMask(D_80116580_i_mask_save);
        return -1;
    }

    return 0;
}
