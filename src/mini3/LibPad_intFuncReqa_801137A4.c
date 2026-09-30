#include "ctx.h"

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0x2C - 0x10];
    s32 unk2C;
    u8 pad30[0x35 - 0x30];
    u8 unk35;
    u8 unk36;
    u8 pad37[0x3C - 0x37];
    u8 *unk3C;
} Port;

extern s32 (*D_80118C18)();
extern s32 D_80118C80;
extern s32 D_80118C40;
extern s32 D_80118C50;
extern s32 D_80118C3C;
extern void (*D_80118C30)(void);
extern void (*D_80118C2C)(void);
extern s32 D_80118C4C;
extern s32 D_80118C78;
extern s32 (*D_80118C08)(Port *, s32);
extern s32 LibPad_padSioRW_8011295C(Port *, s32);
extern s32 LibPad_padSioRW2_80112B34(Port *, s32);

// Psy-Q LIBPAD padif.obj internal, same code as main's LIBPAD_PADIF_0 (0.88 op match): port-interface helper.
void LibPad_intFuncReqa_801137A4(Port *p) {
    D_80118C80 = D_80118C18(p);
    LibPad_padSioRW_8011295C(p, -2);
}
