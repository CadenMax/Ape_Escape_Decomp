#include "ctx.h"
typedef struct {
    u8 pad0[0x28]; u8 *actData; u8 *cmdData; u8 pad30[4]; u8 actLen; u8 cmdLen; u8 cmd; // pending command byte, 0 = plain read
    u8 pad37[0x45 - 0x37]; u8 txCount; u8 pad46[0x57 - 0x46]; u8 unk57[6]; // txCount = bytes sent this exchange
} Port;
// Psy-Q LIBPAD padportd.obj internal, same logic as main's LIBPAD_PADPORTD_2CC, with the port-struct byte fields one lower (0x36/0x35 vs main's 0x37/0x36), a different LIBPAD build: direct-port helper.
s32 LibPad_getTxByte_80114050(Port *p) {
    s32 i = p->txCount - 3;

    switch (p->cmd) {
    case 0:
        if (i < 6 && p->unk57[i] == 0) return 0;
        return (i < p->actLen) ? p->actData[i] : 0;
    case 0x4D:
        return (i < p->cmdLen) ? p->cmdData[i] : 0xFF;
    default:
        return (i < p->cmdLen) ? p->cmdData[i] : 0;
    }
}
