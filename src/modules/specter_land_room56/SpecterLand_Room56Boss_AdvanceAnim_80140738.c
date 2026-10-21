#include "ctx.h"
#include "room56boss.h"

extern Room56BossCtl D_80144BE8_bossCtl;

void SpecterLand_Room56Boss_AdvanceAnim_80140738(void) {
    u16 prev;
    u16 frame;
    Room56BossAnimRange *entry;

    prev = D_80144BE8_bossCtl.animFrame;
    frame = prev + 1;
    D_80144BE8_bossCtl.animFrame = frame;
    entry = (Room56BossAnimRange *)((D_80144BE8_bossCtl.anim * 4) + (u32)D_80144BE8_bossCtl.animTable);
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
