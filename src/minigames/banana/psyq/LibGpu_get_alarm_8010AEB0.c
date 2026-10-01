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
extern s32 func_80110F90(s32);
extern void func_8010B550(char *, ...);
extern s32 func_8011133C(s32);

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_28E4: GPU timeout check: prints 'GPU timeout:que=%d,stat=...' and resets the GPU, returns -1.
s32 LibGpu_get_alarm_8010AEB0(void) {
    if (D_80116584_gpuTimeout < func_80110F90(-1) || D_80116588_gpuTimeoutCount++ > 0xF0000) {
        *D_80116550_gpuStatus;
        func_8010B550(D_80100474_gpuTimeoutFmt, (D_80116570_queueIn - D_80116574_queueOut) & 0x3F, *D_80116550_gpuStatus, *D_8011655C_gpuDmaChcr, *D_80116554_gpuDmaMadr);
        D_80116580_i_mask_save = func_8011133C(0);
        D_80116574_queueOut = 0;
        D_80116570_queueIn = D_80116574_queueOut;
        *D_8011655C_gpuDmaChcr = 0x401;
        *D_8011656C_dmaDpcr |= 0x800;
        *D_80116550_gpuStatus = 0x2000000;
        *D_80116550_gpuStatus = 0x1000000;
        func_8011133C(D_80116580_i_mask_save);
        return -1;
    }
    return 0;
}
