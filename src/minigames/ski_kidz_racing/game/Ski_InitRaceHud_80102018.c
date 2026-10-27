// Sets up the race HUD: the course map sprite and dots, rank sprites, the three time labels, the racer icons, and resets the lap count, lap times, flash timers and message queue.
// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_SetSprt
#define DECLARES_D_80142AC8_fastestLapLabelSprites
#define DECLARES_D_80142AF0_lapTimeLabelSprites
#define DECLARES_D_80145898_totalTimeLabelSprites
#define DECLARES_D_8015D940_rankIconSprites
#define DECLARES_D_80141D58_courseMapSprites
#include "ctx.h"
#include "skiracer.h"
#include "mini2_sprt.h"
#include "libgpu.h"
#include "ski.h"

// Declared as taking p as Sprt * (Sony's declaration in libgpu.h: void SetSprt(SPRT *p)): the shipped code in this file
// needs it.
extern void SetSprt(Sprt *);

// Declared as `Sprt D_80142AC8_fastestLapLabelSprites[]` (ski.h declares `SPRT D_80142AC8_fastestLapLabelSprites[]`):
// the shipped code in this file needs it.
extern Sprt D_80142AC8_fastestLapLabelSprites[];

// Declared as `Sprt D_80142AF0_lapTimeLabelSprites[]` (ski.h declares `SPRT D_80142AF0_lapTimeLabelSprites[]`): the
// shipped code in this file needs it.
extern Sprt D_80142AF0_lapTimeLabelSprites[];

// Declared as `Sprt D_80145898_totalTimeLabelSprites[]` (ski.h declares `SPRT D_80145898_totalTimeLabelSprites[]`): the
// shipped code in this file needs it.
extern Sprt D_80145898_totalTimeLabelSprites[];

// Declared as `Sprt D_8015D940_rankIconSprites[][2]` (ski.h declares `SPRT D_8015D940_rankIconSprites[]`): the shipped
// code in this file needs it.
extern Sprt D_8015D940_rankIconSprites[][2];

// Declared as `Sprt D_80141D58_courseMapSprites[]` (ski.h declares `SPRT D_80141D58_courseMapSprites[]`): the shipped
// code in this file needs it.
extern Sprt D_80141D58_courseMapSprites[];

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern s16 D_8013837C_charIconU[];
extern u8 D_80139924_fastestLapLabel[];
extern u8 D_80139930_lapTimeLabel[];
extern u8 D_8013993C_totalTimeLabel[];

static inline void setspr(Sprt *q, s32 c, s32 x, s32 y, s32 w, s32 h, s32 u, s32 v) {
    q->r0 = c;
    q->g0 = c;
    q->b0 = c;
    q->x0 = x;
    q->y0 = y;
    q->w = w;
    q->h = h;
    q->u0 = u;
    q->v0 = v;
    q->clut = 0;
}

void Ski_InitRaceHud_80102018(void) {
    s16 i;
    s16 j;
    s16 x;
    s32 k;
    s16 u;
    s32 c;
    s16 w;
    s16 h;
    s32 y;
    s32 ii;

    for (i = 0; i < 2; i++) {
        Sprt *q1;
        SetDrawMode(&D_80144E28_courseMapDrawModes[i], 0, 0, 6, 0);
        q1 = &D_80141D58_courseMapSprites[i];
        D_801420B0_textDrawModesCopy[i] = D_8015F228_textDrawModes[i];
        SetSprt(q1);
        SetShadeTex(q1, 1);
        {
            s16 ua;

            if (!(D_801403F8_raceFlags & 0x400)) {
                ua = 0xC;
                x = 0x130;
                q1->y0 = ua;
            } else {
                ua = 0xC;
                x = 0x110;
                q1->y0 = ua;
            }
        }

        w = D_8014039C_courseMapW;
        h = D_80140390_courseMapH;
        x -= w;
        q1->x0 = x;
        D_801403BA_courseMapCenterX = x + w / 2;
        D_801403BC_courseMapCenterY = h / 2 + 0xC;
        // empty do/while(0): block boundary that keeps the center stores ahead of the sprite setup; needed for the byte match
        do {} while (0);
        j = 0;
        {
            // volatile: loads w/h ahead of the sprite stores; needed for the byte match
            s16 ww = *(volatile s16 *)&D_8014039C_courseMapW;
            s16 hh = *(volatile s16 *)&D_80140390_courseMapH;
            D_80141D58_courseMapSprites[i].v0 = 0xA0;
            D_80141D58_courseMapSprites[i].u0 = 0;
            D_80141D58_courseMapSprites[i].clut = 0x781F;
            D_80141D58_courseMapSprites[i].w = ww;
            D_80141D58_courseMapSprites[i].h = hh;
        }

        for (; j < 5; j++) {
            SetTile(&D_80142B28_courseMapDots[i][j]);
            SetShadeTex(&D_80142B28_courseMapDots[i][j], 1);
            D_80142B28_courseMapDots[i][j].w = 3;
            D_80142B28_courseMapDots[i][j].h = 3;
        }
    }

    for (i = 0; i < 4; i++) {
        Sprt *q2 = &D_801558D0_rankSprites[i];
        SetSprt(q2);
        SetSemiTrans(q2, 0);
        SetShadeTex(q2, 1);
        setspr(q2, 0x80, 0x80, 0x68, 0x40, 0x20, 0x80, 0);
    }

    Ski_RenderTextToVram_801011A0(D_80142AC8_fastestLapLabelSprites, 0x80, 0x68, D_80139924_fastestLapLabel);
    Ski_RenderTextToVram_801011A0(D_80142AF0_lapTimeLabelSprites, 0x80, 0x70, D_80139930_lapTimeLabel);
    Ski_RenderTextToVram_801011A0(D_80145898_totalTimeLabelSprites, 0x80, 0x60, D_8013993C_totalTimeLabel);

    for (i = 0; i < 2; i++) {
        D_80142AF0_lapTimeLabelSprites[i].x0 = 0x14;
        D_80142AF0_lapTimeLabelSprites[i].y0 = 0x10;
        D_80142AF0_lapTimeLabelSprites[i].clut = D_80140366_textClut + 5;
        D_80142AC8_fastestLapLabelSprites[i].x0 = 0x14;
        D_80142AC8_fastestLapLabelSprites[i].y0 = 0x40;
        D_80142AC8_fastestLapLabelSprites[i].clut = D_80140366_textClut + 5;
        D_80145898_totalTimeLabelSprites[i].x0 = 0x14;
        D_80145898_totalTimeLabelSprites[i].y0 = 0x58;
        D_80145898_totalTimeLabelSprites[i].clut = D_80140366_textClut + 5;
        j = 0;
        ii = i;
        // goto loop, not do/while: a real inner loop goes through loop.c and compiles
        // differently -- needed for the byte match
    loop3:
        {
            Sprt *q3;
            k = D_80141E30_racers[j].character;
            q3 = (Sprt *)(j * 40 + ii * 20);
            q3 = (Sprt *)((u8 *)q3 + (s32)D_8015D940_rankIconSprites);
            u = D_8013837C_charIconU[k + 1];
            y = (u16)D_8013837C_charIconU[k];
            u -= y;
            c = (u16)D_80141E30_racers[j].character + 0x7C58;

            SetSprt(q3);
            SetSemiTrans(q3, 0);
            SetShadeTex(q3, 1);
            //  Both added terms below are zero: c is nonnegative, and each
            // sprite occupies 20 bytes. Keep the expressions for the original
            // compiler's register allocation across the three setup calls.
            q3->r0 = 0x80 + ((u32)c >> 31);
            q3->g0 = 0x80;
            q3->b0 = 0x80;
            q3->x0 = (ii * 20) & 3;
            q3->y0 = 0;
            q3->w = u;
            q3->h = 0x14;
            q3->u0 = y;
            q3->v0 = 0x20;
            q3->clut = c;
            (&D_8015D940_rankIconSprites[j][ii])->r0 = 0x50;
            (&D_8015D940_rankIconSprites[j][ii])->g0 = 0x50;
            (&D_8015D940_rankIconSprites[j][ii])->b0 = 0x60;
        }

        if (++j < 5) goto loop3;
    }

    if (D_801403F8_raceFlags & 0x80) {
        D_801403B8_lapCount = 4;
    } else {
        D_801403B8_lapCount = D_8014050C_courseLaps;
    }

    D_80140346_curLap = 0;
    D_80140384_lastLapTime.seconds = 0x3E8;
    D_80140384_lastLapTime.ticks = 0;

    for (i = 0; i < 4; i++) {
        D_80142B18_lapTimes[i] = D_80140384_lastLapTime;
        D_80140428_lapFlash[i] = 0;
    }

    for (i = 0; i < 5; i++) {
        D_80179C48_timeFlash[i] = 0;
    }

    for (i = 0; i < 5; i++) {
        D_80144E80_prevRacerTimes[i] = D_80179BB8_racerTimes[i];
    }

    for (i = 0; i < 8; i++) {
        D_8015DA08_messageTimers[i] = 0;
    }

    D_8014040E_propTextCount = 0;
    D_801403D8_textGlyphCount = 0;
    D_80140346_curLap = 0;
}
