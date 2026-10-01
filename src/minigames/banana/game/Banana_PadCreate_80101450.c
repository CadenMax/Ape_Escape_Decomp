#include "ctx.h"

typedef struct {
    s32 state0;                         // Banana_PadCheckPort_801015A4 state[0] for pad index 0: 0 none, 1 found (PadGetState 2), 2 stable (PadGetState 6), 3 main mode set
    s32 state1;                         // Banana_PadCheckPort_801015A4 state[1] for pad index 1: 0 none, 1 found (PadGetState 2), 2 stable (PadGetState 6), 3 main mode set
    u8 recvBuf[0x44];                   // both PadInitDirect receive buffers (0x22 bytes each, port 2 at +0x2A)
    s32 connected;                      // per port (Banana_PadSetConnected_8010180C)
    u8 motor[4];                        // PadSetAct actuator bytes (bzeroed)
    s32 port0MotorTimer0;               // frames left for pad 0 motor 0 (Banana_PadUpdate_801018A8 unk54[0][0]); zeroed here
    s32 port0MotorTimer1;               // frames left for pad 0 motor 1 (Banana_PadUpdate_801018A8 unk54[0][1]); zeroed here
    s32 port1MotorTimer0;               // frames left for pad 1 motor 0 (Banana_PadUpdate_801018A8 unk54[1][0]); zeroed here
    s32 port1MotorTimer1;               // frames left for pad 1 motor 1 (Banana_PadUpdate_801018A8 unk54[1][1]); zeroed here
    u8 held[0xC];                       // held[2] (PAD_* bits), bzeroed 4 bytes here; the declared array runs on over leftStick/rightStick
    u8 *vtable;                         // C++ vtable pointer (D_80100010_padVtable)
} Obj;

extern u8 D_80100010_padVtable[];
extern void func_801077E0(void *, s32);
//  C++ constructor: vtable, three bzero'd members, zeroed fields; returns this.
//    The identical if/else arms (merged by cross-jumping) split the cse block so the
//    stores go through the returned copy in v0, as in the original.
Obj *Banana_PadCreate_80101450(Obj *obj) {
    Obj *r;

    obj->vtable = D_80100010_padVtable;
    func_801077E0(obj->held, 4);
    func_801077E0(obj->recvBuf, 0x44);
    func_801077E0(obj->motor, 4);
    r = obj;
    r->port1MotorTimer1 = 0;
    r->port1MotorTimer0 = 0;
    r->port0MotorTimer1 = 0;
    r->port0MotorTimer0 = 0;
    r->state0 = 0;
    if (r) {
        r->state1 = 0;
    } else {
        r->state1 = 0;
    }
    return r;
}
