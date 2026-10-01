#include "ctx.h"
typedef struct {
    s32 unk0; s32 unk4; s32 unk8; u8 padC[8]; s32 unk14; s32 unk18;
    u8 pad1C[0x46 - 0x1C]; u8 unk46; u8 pad47[2]; u8 unk49;
    u8 pad4A[0x5D - 0x4A]; u8 unk5D[6];
    u8 pad63[0xE3 - 0x63]; u8 unkE3; u8 unkE4; u8 padE5; u16 unkE6; u8 padE8; u8 unkE9; u8 unkEA;
} P;
// Psy-Q LIBPAD padportd.obj internal, same code as main's LIBPAD_PADPORTD_160: direct-port helper.
void LibPad_clrInfo_80113EE4(P *p) {
    s32 i;
    u8 *q;
    if (p->unk49) {
        p->unk49 = 0;
        p->unk46 = 0;
        p->unkE6 = 0;
        p->unk14 = 0;
        p->unk18 = 0;
        p->unkE3 = 0;
        p->unkE4 = 0;
        p->unkE6 = 0;
        p->unkE9 = 0;
        p->unkEA = 0;
        p->unk0 = 0;
        p->unk4 = 0;
        p->unk8 = 0;
        q = p->unk5D;
        for (i = 0; i < 6; i++) {
            *q++ = 0xFF;
        }
    }
}
