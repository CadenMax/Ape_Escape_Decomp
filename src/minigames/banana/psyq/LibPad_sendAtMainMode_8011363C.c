#include "ctx.h"
typedef struct Pad {
    u8 pad0[0x2C];
    u8 *unk2C;
    u8 pad30[0x35 - 0x30];
    u8 unk35;
    u8 unk36;
    u8 pad37[0x46 - 0x37];
    u8 unk46;
    u8 pad47[0x51 - 0x47];
    u8 unk51[0xC];
    u8 unk5D[6];
} Pad;
// Psy-Q LIBPAD padcmd.obj internal, same code as main's LIBPAD_PADCMD_AA0: command-sequence step.
void LibPad_sendAtMainMode_8011363C(Pad *p) {
    s32 m = p->unk46;
    switch (m) {
    case 2:
        p->unk36 = 0x44;
        p->unk2C = p->unk51;
        p->unk35 = m;
        break;
    case 3:
        p->unk36 = 0x4D;
        p->unk2C = p->unk5D;
        p->unk35 = 6;
        break;
    }
}