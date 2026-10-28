// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80116554_gpuDmaMadr
#include "ctx.h"
#include "libetc.h"
#include "libc.h"
#include "mini3_libgpu.h"

// Declared as `volatile s32 *D_80116554_gpuDmaMadr` (mini3_libgpu.h declares `u32 *D_80116554_gpuDmaMadr`): the shipped
// code in this file needs it.
extern volatile s32 *D_80116554_gpuDmaMadr;

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
char D_80100474_gpuTimeoutFmt[] = "GPU timeout:que=%d,stat=%08x,chcr=%08x,madr=%08x\n";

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
