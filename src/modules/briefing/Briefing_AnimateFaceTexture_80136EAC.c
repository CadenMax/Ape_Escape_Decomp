#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    s16 x, y, w, h;
} RECT16;

extern Game D_800EC410_game;
extern u8 *D_800EC414_gamePrim;
extern s32 D_8013BA34_scriptCtlCounter;

extern void SetDrawMove(u8 *, RECT16 *, s32, s32);

void Briefing_AnimateFaceTexture_80136EAC(void) {
    RECT16 r;
    u8 *p;
    Tag *ot;
    s32 t;
    s32 k;
    DrawBuf *buf;

    p = D_800EC410_game.prim;
    t = D_8013BA34_scriptCtlCounter;
    buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    ot = &buf->ot[0xFFF];

    if (t == 4) {
        r.w = 0x10;
        r.h = 0x30;
        r.x = 0x1E0;
        r.y = 0x40;
        SetDrawMove(p, &r, 0x1C0, 0xD0);
        {
            u32 tt = getaddr24(ot);
            setaddr24m(ot, (u32)p << 8);
            setaddr24(p, tt);
        }

        p += 0x18;
        r.w = 0x10;
        r.h = 0x10;
        r.x = 0x1E0;
        r.y = 0x70;
        SetDrawMove(p, &r, 0x1E0, 0xC0);
        {
            u32 tt = getaddr24(ot);
            setaddr24m(ot, (u32)p << 8);
            setaddr24(p, tt);
        }

        p += 0x18;
        D_800EC410_game.prim = p;
        return;
    }

    k = 0;

    if ((u32)(t - 6) < 0x72A) {
        switch (t % 15) {
        case 0:
            k = 1;
            break;
        case 7:
            k = 2;
            break;
        }

        if (k != 0) {
            r.w = 0x10;
            r.h = 0x10;
            r.y = 0xC0;

            switch (k) {
            case 1:
                r.x = 0x1D0;
                break;
            case 2:
                r.x = 0x1E0;
                break;
            }

            SetDrawMove(p, &r, 0x1E0, 0x70);
            {
                u32 tt = getaddr24(ot);
                setaddr24m(ot, (u32)p << 8);
                setaddr24(p, tt);
            }

            p += 0x18;
        }

        k = 0;

        switch (t % 60) {
        case 7:
        case 13:
            k = 1;
            break;
        case 10:
            k = 2;
            break;
        case 16:
            k = 3;
            break;
        }

        if (k != 0) {
            r.w = 0x10;
            r.h = 0x30;
            r.y = 0xD0;

            switch (k) {
            case 1:
                r.x = 0x1D0;
                break;
            case 2:
                r.x = 0x1E0;
                break;
            case 3:
                r.x = 0x1C0;
                break;
            }

            SetDrawMove(p, &r, 0x1E0, 0x40);
            {
                u32 tt = getaddr24(ot);
                setaddr24m(ot, (u32)p << 8);
                setaddr24(p, tt);
            }

            p += 0x18;
        }
    }

    D_800EC414_gamePrim = p;
}
