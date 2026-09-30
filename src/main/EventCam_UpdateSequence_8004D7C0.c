#include "ctx.h"
#include "pad.h"

typedef struct UnkStructB8D80 {
    u8 unk0[0x20];
    s16 unk20;
    s16 unk22;
    s8 unk24;
    s8 unk25;
    s8 unk26;
    s8 unk27;
    u8 unk28;
} UnkStructB8D80;

extern UnkStructB8D80 D_800B8D80;
extern Pad D_800E53E0;
extern u8 *D_800E69F4;

extern void EventCam_EndSequence_8004D714(void);
extern void EventCam_Load_8004D154(s32);

void EventCam_UpdateSequence_8004D7C0(void) {
    if (D_800B8D80.unk24 != 0) {
        if (D_800B8D80.unk20 == 0) {
            if (--D_800B8D80.unk24 == 0) {
                EventCam_EndSequence_8004D714();
            } else {
                EventCam_Load_8004D154((s32) (D_800E69F4 + D_800B8D80.unk25 * 32));
                if (D_800B8D80.unk28 != 0) {
                    D_800B8D80.unk22 = 0;
                    D_800B8D80.unk28 = 0;
                }
                D_800B8D80.unk25++;
                D_800B8D80.unk26 = D_800B8D80.unk25;
            }
        }
        if ((D_800E53E0.held & D_800E53E0.changed) & 0x8E0) {
            EventCam_EndSequence_8004D714();
        }
    }
}
