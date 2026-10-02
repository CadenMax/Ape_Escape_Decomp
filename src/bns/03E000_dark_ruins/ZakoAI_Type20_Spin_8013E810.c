#include "ctx.h"

typedef struct {
    s32 hitState;                       // +0x00 of D_801413F0_type20Stack: 0 none, 1 a segment was hit, 2 a segment was knocked out
    s32 hitCooldown;                    // +0x04 of D_801413F0_type20Stack: frames during which segment hits are ignored
    s32 dropVel;                        // +0x08 of D_801413F0_type20Stack: fall speed of the segments above a knocked-out one (+4 per frame; reversed to -dropVel/4 each time dropOffset reaches 0x118)
    s32 dropOffset;                     // +0x0C of D_801413F0_type20Stack: y offset of the segments above the knocked-out one, up to 0x118 (one segment)
    s32 hitSegment;                     // +0x10 of D_801413F0_type20Stack: segment number (Zako.unk8F) of the segment hit last
    s32 newHit;                         // +0x14 of D_801413F0_type20Stack: 1 when a segment hit has not been handled yet
    s32 spinAngle;                      // +0x18 of D_801413F0_type20Stack: stack spin angle, 0-4095 (alias D_80141408_type20StackSpin)
    s32 unk1C;
    s32 spinAdd;                        // +0x20 of D_801413F0_type20Stack: degrees per frame added to the base spin of 3; +2 after each knockout
} UnkStruct8013E810;

extern UnkStruct8013E810 D_801413F0_type20Stack;

void ZakoAI_Type20_Spin_8013E810(void) {
    s32 temp;

    temp = D_801413F0_type20Stack.spinAngle + (((D_801413F0_type20Stack.spinAdd + 3) << 12) / 360);
    D_801413F0_type20Stack.spinAngle = temp % 4096;
}
