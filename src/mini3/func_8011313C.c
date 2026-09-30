#include "ctx.h"

typedef struct Pad {
    u8 pad0[0x46];
    u8 unk46;
    u8 unk47;
    u8 unk48;
} Pad;

extern void func_80113724(Pad *, u8);
extern void func_80113744(Pad *, u8);
extern void func_80113764(Pad *, u8);
extern void func_80113784(Pad *);

// Psy-Q LIBPAD padcmd.obj internal, same code as main's LIBPAD_PADCMD_41C (0x8002D1AC): command-sequence step.
void func_8011313C(Pad *arg0) {
    switch (arg0->unk46) {
    case 2:
        func_80113724(arg0, arg0->unk47);
        break;
    case 3:
        func_80113744(arg0, arg0->unk47);
        break;
    case 4:
        if (arg0->unk48 == 0) {
            func_80113764(arg0, arg0->unk47);
        } else {
            func_80113784(arg0);
        }
        break;
    }
}
