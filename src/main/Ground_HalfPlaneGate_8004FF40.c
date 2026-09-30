#include "ctx.h"

typedef struct {
    s16 unk0;
    u8 pad2[0x2];
    s16 unk4;
    u8 pad6[0xA];
    u8 unk10;
} Trigger;

typedef struct {
    s32 unk0;
    u8 pad4[0x4];
    s32 unk8;
} Pos;

// room object sub-shapes 0x4E-0x51: true when the point is on one side (z <, x <, z >, x >) of the object's centre line
s32 Ground_HalfPlaneGate_8004FF40(Trigger *arg0, Pos *arg1) {
    switch (arg0->unk10) {
    case 0x4E:
        if (arg1->unk8 < arg0->unk4) {
            return 1;
        }
        break;
    case 0x4F:
        if (arg1->unk0 < arg0->unk0) {
            return 1;
        }
        break;
    case 0x50:
        if (arg0->unk4 < arg1->unk8) {
            return 1;
        }
        break;
    case 0x51:
        if (arg0->unk0 < arg1->unk0) {
            return 1;
        }
        break;
    }
    return 0;
}
