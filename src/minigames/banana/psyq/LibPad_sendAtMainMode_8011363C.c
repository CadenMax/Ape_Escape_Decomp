#include "ctx.h"
typedef struct Pad {
    u8 pad0[0x2C];
    u8 *cmdData;                        // command data
    u8 pad30[0x35 - 0x30];
    u8 cmdLen;                          // command data length
    u8 cmd;                             // pending command byte, 0 = plain read
    u8 pad37[0x46 - 0x37];
    u8 step;                            // command-sequence step: 0 waiting for a pad (curId == 0), 1 start, 2-4 load steps, 0xFE done, 0xFF finished
    u8 pad47[0x51 - 0x47];
    u8 unk51[0xC];
    u8 actAlign[6];                     // actuator alignment table, 6 bytes, 0xFF = unused
} Pad;
// Psy-Q LIBPAD padcmd.obj internal, same logic as main's LIBPAD_PADCMD_AA0 but with cmd/cmdLen one byte lower in the port struct (0x36/0x35 vs main's 0x37/0x36), a different LIBPAD build: command-sequence step.
void LibPad_sendAtMainMode_8011363C(Pad *p) {
    s32 m = p->step;
    switch (m) {
    case 2:
        p->cmd = 0x44;
        p->cmdData = p->unk51;
        p->cmdLen = m;
        break;
    case 3:
        p->cmd = 0x4D;
        p->cmdData = p->actAlign;
        p->cmdLen = 6;
        break;
    }
}