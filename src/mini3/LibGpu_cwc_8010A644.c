#include "ctx.h"

extern u32 *D_80116550_gpuStatus;
extern u32 *D_80116554;
extern u32 *D_80116558;
extern u32 *D_8011655C_gpuDmaChcr;

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_2078: starts a GPU DMA transfer of a packet.
void LibGpu_cwc_8010A644(u32 addr) {
    *D_80116550_gpuStatus = 0x04000002;
    *D_80116554 = addr;
    *D_80116558 = 0;
    *D_8011655C_gpuDmaChcr = 0x01000401;
}
