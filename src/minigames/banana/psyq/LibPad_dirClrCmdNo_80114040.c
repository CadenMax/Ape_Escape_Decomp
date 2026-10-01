#include "ctx.h"
typedef struct { u8 pad[0x36]; u8 cmd; u8 lastCmd; } P; // command just completed
// Psy-Q LIBPAD padportd.obj internal, same code as main's LIBPAD_PADPORTD_2BC: direct-port helper.
void LibPad_dirClrCmdNo_80114040(P *p) {
    u8 t = p->cmd;
    p->cmd = 0;
    p->lastCmd = t;
}
