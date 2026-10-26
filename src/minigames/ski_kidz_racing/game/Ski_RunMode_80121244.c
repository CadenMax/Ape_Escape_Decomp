#include "ctx.h"
#include "skiracer.h"
#include "ski.h"

extern u16 D_80140380_player1Char;
extern u16 D_801403A0_player2Char;
extern s16 D_801403B6_sameCharMode;
extern u16 D_8014043A_course;
extern s16 D_80140364_activePad;
extern s16 D_801404DE_hasReplay;
extern s16 D_801403F8_raceFlags;
extern u16 D_8014040C_options;
extern s32 D_80140394_padHeld;
extern s16 D_801404D0_courseRanks[3];

extern SkiRacer D_80141E30_racers[];
extern s16 D_80179D38_rankOrder[];
extern s16 D_80179D58_gridOrder[];

extern void Ski_RollRivalTimes_80122FD0(void);
extern s16 Ski_RaceLoop_80121BD8(u16 mode);
extern void VSync(s32);
extern void SetDispMask(s32);
extern void Ski_FadeOutBGM_8011F490(s16 frames);
extern s16 Ski_HubMenu_801085E4(u16, s16);
extern void Ski_RefPagesScreen_80109DA0(void);

// Mode 0: attract/title loop until the main menu returns Start (2) / Match Race (3) / Quit (-1). Modes 1 and 2: hub state machine; state = Ski_HubMenu result + 1 (1 character select, 2 course select, 3 time trial 0xC0, 4 race 0x40 then replay 0x10 if placed top 3, 5 replay, 6 SKREF pages, 7 split-screen race 0x440).
s16 Ski_RunMode_80121244(s16 mode) {
    s16 state;
    s16 cur;
    u16 sel;
    s16 ret;
    s16 old;
    s16 k;
    s16 t;

    if (D_80140380_player1Char >= 5) {
        D_80140380_player1Char = 0;
    }

    if (D_801403A0_player2Char >= 5) {
        D_801403A0_player2Char = 1;
    }

    D_801403B6_sameCharMode = 0;

    if (D_8014043A_course >= 3) {
        D_8014043A_course = 0;
    }

    cur = D_8014043A_course;
    D_8014043A_course = 0;
    do {
        Ski_RollRivalTimes_80122FD0();
    } while ((s16)++D_8014043A_course < 3);

    D_8014043A_course = cur;
    ret = 0;
    Ski_RollRivalTimes_80122FD0();
    D_80140364_activePad = 0;

    if (mode == 0) {
        for (;;) {
            D_801404DE_hasReplay = 0;
            ret = Ski_RaceLoop_80121BD8(0x20);
            VSync(0);
            SetDispMask(0);
            Ski_ClearFrameBuffers_8011EB8C();

            if ((u16)ret >= 2) {
                break;
            }

            if ((s16)++D_8014043A_course >= 3) {
                D_8014043A_course = 0;
            }
        }

        Ski_FadeOutBGM_8011F490(0x32);
    } else {
        sel = 0;
        state = sel;
        D_801404DE_hasReplay = 0;

        do {
            if (mode != 1) {
                D_801403F8_raceFlags = 0x400;
            } else {
                D_801403F8_raceFlags = 0;
            }

            switch (state) {
            case 0:
                ret = Ski_HubMenu_801085E4(sel, mode - 1);
                VSync(0);
                SetDispMask(0);
                Ski_ClearFrameBuffers_8011EB8C();

                if (ret >= 0) {
                    state = ret + 1;
                } else {
                    state = -1;
                }
                break;
            case 1:
                if (mode == 1) {
                    old = 8;
                    old = D_80140380_player1Char + (D_801403B6_sameCharMode << old);
                    // Called through a cast where the bytes need it: it passes s32 where the function takes s16; it passes s32 where the function takes u16; it reads the s16 return value as s32.
                    t = ((s32 (*)(s32, s32))Ski_CharacterSelect_80107170)((s16)D_80140380_player1Char, 3);
                    ret = t;

                    if (t >= 0) {
                        D_80140380_player1Char = t;

                        for (cur = 0; cur < 5; cur++) {
                            D_80141E30_racers[cur].character = cur;
                        }

                        D_801403B6_sameCharMode = 0;

                        if ((D_8014040C_options & 0x2000) && (D_80140394_padHeld & 0x100)) {
                            D_801403B6_sameCharMode = 1;
                        }
                    }

                    VSync(0);
                    SetDispMask(0);
                    Ski_ClearFrameBuffers_8011EB8C();

                    if ((s16)D_80140380_player1Char + (D_801403B6_sameCharMode << 8) != old) {
                        Ski_RollRivalTimes_80122FD0();
                        D_801404DE_hasReplay = 0;
                    }

                    state = 0;
                    sel = (u32)~ret >> 31;
                } else {
                    // Called through a cast where the bytes need it: it passes s32 where the function takes s16; it passes s32 where the function takes u16; it reads the s16 return value as s32.
                    t = ((s32 (*)(s32, s32))Ski_CharacterSelect_80107170)((s16)D_80140380_player1Char, 5);
                    if (t >= 0) {
                        D_80140380_player1Char = t;
                    }

                    // Called through a cast where the bytes need it: it passes s32 where the function takes s16; it passes s32 where the function takes u16; it reads the s16 return value as s32.
                    t = ((s32 (*)(s32, s32))Ski_CharacterSelect_80107170)((s16)D_801403A0_player2Char, 10);
                    if (t >= 0) {
                        D_801403A0_player2Char = t;
                    }

                    ret = t;
                    VSync(0);
                    SetDispMask(0);
                    Ski_ClearFrameBuffers_8011EB8C();
                    state = 0;
                    sel = 1;
                }
                break;
            case 2:
                t = D_8014043A_course;
                // Called through a cast where the bytes need it: it passes s32 where the function takes u16; it reads the s16 return value as s32.
                old = ((s32 (*)(s32))Ski_CourseSelect_8010560C)(mode == 1);
                ret = old;
                VSync(0);
                SetDispMask(0);
                Ski_ClearFrameBuffers_8011EB8C();

                if ((s16)D_8014043A_course != t) {
                    Ski_RollRivalTimes_80122FD0();
                    D_801404DE_hasReplay = 0;
                }

                state = 0;
                sel = 2;

                if (old < 0) {
                    sel = 1;
                }
                break;
            case 3:
                D_801404DE_hasReplay = 0;

                for (cur = 0; cur < 5; cur++) {
                    D_80179D38_rankOrder[cur] = D_80179D58_gridOrder[cur];
                }

                ret = Ski_RaceLoop_80121BD8(0xC0);

                for (cur = 0; cur < 5; cur++) {
                    D_80179D58_gridOrder[cur] = D_80179D38_rankOrder[cur];
                }

                VSync(0);
                SetDispMask(0);
                Ski_ClearFrameBuffers_8011EB8C();
                sel = 3;
                state = 0;
                break;
            case 4:
                D_801404DE_hasReplay = 0;

                for (cur = 0; cur < 5; cur++) {
                    D_80179D38_rankOrder[cur] = D_80179D58_gridOrder[cur];
                }

                ret = Ski_RaceLoop_80121BD8(0x40);
                VSync(0);
                SetDispMask(0);
                Ski_ClearFrameBuffers_8011EB8C();
                k = 5;

                if (D_80141E30_racers[(s16)D_80140380_player1Char].flags & 0x6000) {
                    for (cur = 0; cur < 5; cur++) {
                        if (D_80179D38_rankOrder[cur] == (s16)D_80140380_player1Char) {
                            break;
                        }
                    }

                    k = cur;

                    if (!(D_8014040C_options & 0x4000)) {
                        cur |= 8;
                    }

                    if (cur < D_801404D0_courseRanks[(s16)D_8014043A_course]) {
                        D_801404D0_courseRanks[(s16)D_8014043A_course] = cur;
                    }

                    for (cur = 0; cur < 3; cur++) {
                        if (D_801404D0_courseRanks[cur] >= 9) {
                            break;
                        }
                    }

                    if (cur >= 3) {
                        D_8014040C_options |= 0xC000;
                    }

                    for (cur = 0; cur < 3; cur++) {
                        if (D_801404D0_courseRanks[cur] > 0) {
                            break;
                        }
                    }

                    if (cur >= 3) {
                        D_8014040C_options |= 0x2000;
                    }

                    if (D_8014040C_options & 0x4000) {
                        for (cur = 0; cur < 3; cur++) {
                            if (D_801404D0_courseRanks[cur] & 8) {
                                D_801404D0_courseRanks[cur] = 4;
                            }
                        }
                    }
                }

                if (ret >= 0 && k < 3) {
                    D_801404DE_hasReplay = 1;

                    for (cur = 0; cur < 5; cur++) {
                        D_80179D38_rankOrder[cur] = D_80179D58_gridOrder[cur];
                    }

                    ret = Ski_RaceLoop_80121BD8(0x10);
                    VSync(0);
                    SetDispMask(0);
                    Ski_ClearFrameBuffers_8011EB8C();
                }

                state = 0;
                sel = 1;
                break;
            case 5:
                if (D_801404DE_hasReplay != 0) {
                    for (cur = 0; cur < 5; cur++) {
                        D_80179D38_rankOrder[cur] = D_80179D58_gridOrder[cur];
                    }

                    ret = Ski_RaceLoop_80121BD8(0x10);
                    VSync(0);
                    SetDispMask(0);
                    Ski_ClearFrameBuffers_8011EB8C();
                }

                state = 0;
                sel = 4;
                break;
            case 6:
                sel = 3;
                Ski_RefPagesScreen_80109DA0();
                state = 0;

                if (mode == 1) {
                    sel = 5;
                }
                break;
            case 7:
                D_801404DE_hasReplay = 0;

                for (cur = 0; cur < 5; cur++) {
                    D_80179D38_rankOrder[cur] = D_80179D58_gridOrder[cur];
                }

                ret = Ski_RaceLoop_80121BD8(0x440);
                VSync(0);
                SetDispMask(0);
                Ski_ClearFrameBuffers_8011EB8C();
                sel = 2;
                state = 0;
                break;
            }
        } while (state >= 0);
    }

    return ret;
}
