#include "ctx.h"
#include "galaxymonkey.h"
#include "game.h"

extern GalaxyText D_8013FCC0_text;
extern Game D_800EC410_game;
extern void Sound_PlaySE_800878D0(s32);
extern void GalaxyMonkey_DrawText_801383A8(s32, s32, u8 *, s32);

void GalaxyMonkey_UpdateMessage_80138150(void) {
    u8 *dst = (u8 *)0x1F800000, *src;
    s32 play, i, n;
    u8 c;

    if (D_8013FCC0_text.state) {
        play = 1;
        src = D_8013FCC0_text.text;
        D_8013FCC0_text.clut = D_8013FCC0_text.msgClut;
        n = D_8013FCC0_text.frame >> 3;
        for (i = 0; i < n; i++) {
            c = *src++;
            if (!c) {
                play = 0;
                break;
            }

            *dst++ = c;
        }

        if (D_800EC410_game.frame & 4) {
            *dst++ = 99;
        }

        *dst = 0;

        if (D_8013FCC0_text.frame & 7) {
            play = 0;
        }

        if (play) {
            Sound_PlaySE_800878D0(0xA4);
        }

        GalaxyMonkey_DrawText_801383A8(D_8013FCC0_text.x, D_8013FCC0_text.y,
                      (u8 *)0x1F800000, 0x808080);

        if (D_8013FCC0_text.state > 0) {
            D_8013FCC0_text.frame++;
            if (D_8013FCC0_text.frame > D_8013FCC0_text.time) {
                D_8013FCC0_text.state = -1;
            }
        } else {
            if (D_8013FCC0_text.frame <= 0) {
                D_8013FCC0_text.state = 0;
            } else {
                D_8013FCC0_text.frame -= 4;
            }
        }
    }
}
