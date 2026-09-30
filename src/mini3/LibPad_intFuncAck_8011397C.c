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

// Psy-Q LIBPAD padif.obj, main's LIBPAD_PADIF_1CC slot: one _padSioRW2 exchange, -9 on a bad reply.
s32 LibPad_intFuncAck_8011397C(Port *p) {
    s32 r;
    s32 a;

    a = 0;
    if ((*p->unk3C >> 4) == 8) {
        a = p->unk36 == 0;
    }
    r = LibPad_padSioRW2_80112B34(p, (u8)D_80118C08(p, a));
    if (r == 0x5A || r == 0 || r < 0) {
        return r;
    }
    return -9;
}
