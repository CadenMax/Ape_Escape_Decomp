#include "ctx.h"
typedef struct {
    u8 pad0[0x28]; u8 *unk28; u8 *unk2C; u8 pad30[4]; u8 unk34; u8 unk35; u8 unk36;
    u8 pad37[0x45 - 0x37]; u8 unk45; u8 pad46[0x57 - 0x46]; u8 unk57[6];
} Port;
// Psy-Q LIBPAD padportd.obj internal, same code as main's LIBPAD_PADPORTD_2CC: direct-port helper.
s32 LibPad_getTxByte_80114050(Port *p) {
    s32 i = p->unk45 - 3;
    switch (p->unk36) {
    case 0:
        if (i < 6 && p->unk57[i] == 0) return 0;
        return (i < p->unk34) ? p->unk28[i] : 0;
    case 0x4D:
        return (i < p->unk35) ? p->unk2C[i] : 0xFF;
    default:
        return (i < p->unk35) ? p->unk2C[i] : 0;
    }
}
