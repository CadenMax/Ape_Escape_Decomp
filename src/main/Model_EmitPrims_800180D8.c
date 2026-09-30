#include "ctx.h"

/* RFC/GFC/BFC (control regs 21-23) written one at a time from a general
 * register -- local, gte_extra.h style (gte_ldfcdir writes all three at once) */
#define gte_ldRFC( r0 ) __asm__ volatile ( \
        "ctc2   %0, $21"                    \
        :                                   \
        : "r"( r0 ) )

#define gte_ldGFC( r0 ) __asm__ volatile ( \
        "ctc2   %0, $22"                    \
        :                                   \
        : "r"( r0 ) )

#define gte_ldBFC( r0 ) __asm__ volatile ( \
        "ctc2   %0, $23"                    \
        :                                   \
        : "r"( r0 ) )

typedef struct {
    u8 pad0[0x1C];
    u8 r;
    u8 g;
    u8 b;
} UnkEC060;

extern UnkEC060 D_800EC060_roomGrid;

extern u8 *Model_EmitF3_80018EC0(void *, u8 *, void *);
extern u8 *Model_EmitFT3_8001980C(void *, u8 *, void *);
extern u8 *Model_EmitF4_800191F8(void *, u8 *, void *);
extern u8 *Model_EmitFT4_8001A5B8(void *, u8 *, void *);
extern u8 *Model_EmitG3_80018270(void *, u8 *, void *);
extern u8 *Model_EmitGT3_80019DFC(void *, u8 *, void *);
extern u8 *Model_EmitG4_80018624(void *, u8 *, void *);
extern u8 *func_8001B3EC(void *, u8 *, void *);

// Emits a model's polygons from projected vertices into an ordering table.
void Model_EmitPrims_800180D8(void *ot, u8 *p, void *arg2) {
    s32 code;

    code = p[3] & 0xFC;
    gte_ldRFC(0);
    gte_ldGFC(0);
    gte_ldBFC(0);
    if (code == 0x24) {
        p = Model_EmitFT3_8001980C(ot, p, arg2);
        code = p[3] & 0xFC;
    }
    if (code == 0x2C) {
        p = Model_EmitFT4_8001A5B8(ot, p, arg2);
        code = p[3] & 0xFC;
    }
    if (code == 0x34) {
        p = Model_EmitGT3_80019DFC(ot, p, arg2);
        code = p[3] & 0xFC;
    }
    if (code == 0x3C) {
        p = func_8001B3EC(ot, p, arg2);
        code = p[3] & 0xFC;
    }
    gte_ldRFC(D_800EC060_roomGrid.r);
    gte_ldGFC(D_800EC060_roomGrid.g);
    gte_ldBFC(D_800EC060_roomGrid.b);
    if (code == 0x20) {
        p = Model_EmitF3_80018EC0(ot, p, arg2);
        code = p[3] & 0xFC;
    }
    if (code == 0x28) {
        p = Model_EmitF4_800191F8(ot, p, arg2);
        code = p[3] & 0xFC;
    }
    if (code == 0x30) {
        p = Model_EmitG3_80018270(ot, p, arg2);
        code = p[3] & 0xFC;
    }
    if (code == 0x38) {
        Model_EmitG4_80018624(ot, p, arg2);
    }
}
