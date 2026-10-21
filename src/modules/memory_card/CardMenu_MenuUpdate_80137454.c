#include "ctx.h"

extern s16 D_8013AF7A_actionCursor;
extern s16 D_8013AF8E_fadeState;
extern s16 D_8013AF94_pocketEnabled;
extern s32 D_800E5548_padRepeat;

extern void CardMenu_DrawMenuTitle_8013FB60(s16);
extern void CardMenu_DrawMenuSprite_80139D08(void);
extern void CardMenu_DrawBackground_80139A80(void);
extern s32 CardMenu_CancelPressed_8013A454(void);
extern s32 CardMenu_ConfirmPressed_8013A418(void);
extern void Sound_PlaySE_800878D0(s32);

s16 CardMenu_MenuUpdate_80137454(void) {
    s16 minCursor;
    s16 prev;
    s16 next;

    CardMenu_DrawMenuTitle_8013FB60(D_8013AF7A_actionCursor);
    CardMenu_DrawMenuSprite_80139D08();
    CardMenu_DrawBackground_80139A80();

    if (D_8013AF8E_fadeState == 1) {
        if (CardMenu_CancelPressed_8013A454() != 0) {
            Sound_PlaySE_800878D0(1);
            return 3;
        }

        if (CardMenu_ConfirmPressed_8013A418() != 0) {
            Sound_PlaySE_800878D0(3);
            return D_8013AF7A_actionCursor;
        }

        minCursor = D_8013AF94_pocketEnabled == 0; // pocketEnabled is only ever set to 0 in this build; held at 1 the PocketStation entry (cursor 0) becomes selectable (seen in the running game)

        if (D_800E5548_padRepeat == 0x8000) {
            prev = (u16)D_8013AF7A_actionCursor - 1;
            D_8013AF7A_actionCursor = prev;

            if (prev < minCursor) {
                D_8013AF7A_actionCursor = minCursor;
            } else {
                Sound_PlaySE_800878D0(0);
            }
        }

        if (D_800E5548_padRepeat == 0x2000) {
            next = (u16)D_8013AF7A_actionCursor + 1;
            D_8013AF7A_actionCursor = next;

            if (next >= 3) {
                D_8013AF7A_actionCursor = 2;
            } else {
                Sound_PlaySE_800878D0(0);
            }
        }

        return -1;
    }

    return -1;
}
