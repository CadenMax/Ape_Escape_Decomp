#include "ctx.h"
typedef struct {
    s32 idTable; s32 actInfo; s32 combInfo; u8 padC[8]; s32 sendFunc; s32 recvFunc; // command-sequence receive step
    u8 pad1C[0x46 - 0x1C]; u8 step; u8 pad47[2]; u8 state; // port state; PadGetState returns it, but reports 2 and 3 as 1 and 6 as 4 in some cases
    u8 pad4A[0x5D - 0x4A]; u8 actAlign[6]; // actuator alignment table, 6 bytes, 0xFF = unused
    u8 pad63[0xE3 - 0x63]; u8 idCount; u8 curExOffs; u8 padE5; u16 curExId; u8 padE8; u8 actCount; u8 combCount; // combination entries (PadInfoComb with a < 0)
} P;
// Psy-Q LIBPAD padportd.obj internal, same code as main's LIBPAD_PADPORTD_160: direct-port helper.
void LibPad_clrInfo_80113EE4(P *p) {
    s32 i;
    u8 *q;

    if (p->state) {
        p->state = 0;
        p->step = 0;
        p->curExId = 0;
        p->sendFunc = 0;
        p->recvFunc = 0;
        p->idCount = 0;
        p->curExOffs = 0;
        p->curExId = 0;
        p->actCount = 0;
        p->combCount = 0;
        p->idTable = 0;
        p->actInfo = 0;
        p->combInfo = 0;
        q = p->actAlign;

        for (i = 0; i < 6; i++) {
            *q++ = 0xFF;
        }
    }
}
