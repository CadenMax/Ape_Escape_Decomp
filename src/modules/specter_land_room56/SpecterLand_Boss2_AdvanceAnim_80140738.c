#include "ctx.h"
#include "specterboss2.h"

extern Boss2Ctl D_80144BE8_bossCtl;

void SpecterLand_Boss2_AdvanceAnim_80140738(void) {
    u16 prev;
    u16 frame;
    Boss2AnimRange *entry;

    prev = D_80144BE8_bossCtl.animFrame;
    frame = prev + 1;
    D_80144BE8_bossCtl.animFrame = frame;
    entry = (Boss2AnimRange *)((D_80144BE8_bossCtl.anim * 4) + (u32)D_80144BE8_bossCtl.animTable);
    if (frame == entry->end) {
        D_80144BE8_bossCtl.animPlaying = 0;
    }
    if (entry->end < frame) {
        if (D_80144BE8_bossCtl.animHold == 1) {
            D_80144BE8_bossCtl.animFrame = prev;
            return;
        }
        D_80144BE8_bossCtl.animFrame = entry->start;
    }
}
