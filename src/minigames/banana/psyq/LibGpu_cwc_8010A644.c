// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80116550_gpuStatus
#define DECLARES_D_8011655C_gpuDmaChcr
#include "ctx.h"
#include "mini3_libgpu.h"

// Declared as `u32 *D_80116550_gpuStatus` (mini3_libgpu.h declares `volatile u32 *D_80116550_gpuStatus`): the shipped
// code in this file needs it.
extern u32 *D_80116550_gpuStatus;

// Declared as `u32 *D_8011655C_gpuDmaChcr` (mini3_libgpu.h declares `volatile u32 *D_8011655C_gpuDmaChcr`): the shipped
// code in this file needs it.
extern u32 *D_8011655C_gpuDmaChcr;

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern u32 *D_80116558_gpuDmaBcr;

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_2078: starts a GPU DMA transfer of a packet.
void LibGpu_cwc_8010A644(u32 addr) {
    *D_80116550_gpuStatus = 0x04000002;
    *D_80116554_gpuDmaMadr = addr;
    *D_80116558_gpuDmaBcr = 0;
    *D_8011655C_gpuDmaChcr = 0x01000401;
}
