#include "ctx.h"

typedef struct {
    u8 pad0[0x34];
    u16 unk34;
    u8 pad36[0x72 - 0x36];
    s16 unk72;
    u8 pad74[0x80 - 0x74];
} Obj;

extern u16 D_800BCE48;
extern u16 D_800BCE68;
extern s16 D_800BCE7E;
extern u16 D_800BCF02;
extern s16 D_800BCE2C;
extern s16 D_800BCFA6;
extern s16 D_800BCEC0;
extern u16 D_800BCED4;
extern s32 D_800BCE5C;
extern s16 D_800BCF98[3];

extern Obj D_80141E30[];
extern s16 D_80179D38[];
extern s16 D_80179D58[];

extern void Ski_RollRivalTimes_80122FD0(void);
extern s16 Ski_RaceLoop_80121BD8(s32);
extern void func_8012C4F8(s32);
extern void func_8012515C(s32);
extern void Ski_ClearFrameBuffers_8011EB8C(void);
extern void Ski_FadeOutBGM_8011F490(s32);
extern s16 Ski_HubMenu_801085E4(u16, s16);
extern s32 Ski_CharacterSelect_80107170(s32, s32);
extern s32 Ski_CourseSelect_8010560C(s32);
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

    if (D_800BCE48 >= 5) {
        D_800BCE48 = 0;
    }
    if (D_800BCE68 >= 5) {
        D_800BCE68 = 1;
    }
    D_800BCE7E = 0;
    if (D_800BCF02 >= 3) {
        D_800BCF02 = 0;
    }
    cur = D_800BCF02;
    D_800BCF02 = 0;
    do {
        Ski_RollRivalTimes_80122FD0();
    } while ((s16)++D_800BCF02 < 3);
    D_800BCF02 = cur;
    ret = 0;
    Ski_RollRivalTimes_80122FD0();
    D_800BCE2C = 0;
    if (mode == 0) {
        for (;;) {
            D_800BCFA6 = 0;
            ret = Ski_RaceLoop_80121BD8(0x20);
            func_8012C4F8(0);
            func_8012515C(0);
            Ski_ClearFrameBuffers_8011EB8C();
            if ((u16)ret >= 2) {
                break;
            }
            if ((s16)++D_800BCF02 >= 3) {
                D_800BCF02 = 0;
            }
        }
        Ski_FadeOutBGM_8011F490(0x32);
        goto end;
    }
    sel = 0;
    state = sel;
    D_800BCFA6 = 0;
    do {
        if (mode != 1) {
            D_800BCEC0 = 0x400;
        } else {
            D_800BCEC0 = 0;
        }
        switch (state) {
        case 0:
            ret = Ski_HubMenu_801085E4(sel, mode - 1);
            func_8012C4F8(0);
            func_8012515C(0);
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
                old = D_800BCE48 + (D_800BCE7E << old);
                t = Ski_CharacterSelect_80107170((s16)D_800BCE48, 3);
                ret = t;
                if (t >= 0) {
                    D_800BCE48 = t;
                    for (cur = 0; cur < 5; cur++) {
                        D_80141E30[cur].unk72 = cur;
                    }
                    D_800BCE7E = 0;
                    if ((D_800BCED4 & 0x2000) && (D_800BCE5C & 0x100)) {
                        D_800BCE7E = 1;
                    }
                }
                func_8012C4F8(0);
                func_8012515C(0);
                Ski_ClearFrameBuffers_8011EB8C();
                if ((s16)D_800BCE48 + (D_800BCE7E << 8) != old) {
                    Ski_RollRivalTimes_80122FD0();
                    D_800BCFA6 = 0;
                }
                state = 0;
                sel = (u32)~ret >> 31;
            } else {
                t = Ski_CharacterSelect_80107170((s16)D_800BCE48, 5);
                if (t >= 0) {
                    D_800BCE48 = t;
                }
                t = Ski_CharacterSelect_80107170((s16)D_800BCE68, 10);
                if (t >= 0) {
                    D_800BCE68 = t;
                }
                ret = t;
                func_8012C4F8(0);
                func_8012515C(0);
                Ski_ClearFrameBuffers_8011EB8C();
                state = 0;
                sel = 1;
            }
            break;
        case 2:
            t = D_800BCF02;
            old = Ski_CourseSelect_8010560C(mode == 1);
            ret = old;
            func_8012C4F8(0);
            func_8012515C(0);
            Ski_ClearFrameBuffers_8011EB8C();
            if ((s16)D_800BCF02 != t) {
                Ski_RollRivalTimes_80122FD0();
                D_800BCFA6 = 0;
            }
            state = 0;
            sel = 2;
            if (old < 0) {
                sel = 1;
            }
            break;
        case 3:
            D_800BCFA6 = 0;
            for (cur = 0; cur < 5; cur++) {
                D_80179D38[cur] = D_80179D58[cur];
            }
            ret = Ski_RaceLoop_80121BD8(0xC0);
            for (cur = 0; cur < 5; cur++) {
                D_80179D58[cur] = D_80179D38[cur];
            }
            func_8012C4F8(0);
            func_8012515C(0);
            Ski_ClearFrameBuffers_8011EB8C();
            sel = 3;
            state = 0;
            break;
        case 4:
            D_800BCFA6 = 0;
            for (cur = 0; cur < 5; cur++) {
                D_80179D38[cur] = D_80179D58[cur];
            }
            ret = Ski_RaceLoop_80121BD8(0x40);
            func_8012C4F8(0);
            func_8012515C(0);
            Ski_ClearFrameBuffers_8011EB8C();
            k = 5;
            if (D_80141E30[(s16)D_800BCE48].unk34 & 0x6000) {
                for (cur = 0; cur < 5; cur++) {
                    if (D_80179D38[cur] == (s16)D_800BCE48) {
                        break;
                    }
                }
                k = cur;
                if (!(D_800BCED4 & 0x4000)) {
                    cur |= 8;
                }
                if (cur < D_800BCF98[(s16)D_800BCF02]) {
                    D_800BCF98[(s16)D_800BCF02] = cur;
                }
                for (cur = 0; cur < 3; cur++) {
                    if (D_800BCF98[cur] >= 9) {
                        break;
                    }
                }
                if (cur >= 3) {
                    D_800BCED4 |= 0xC000;
                }
                for (cur = 0; cur < 3; cur++) {
                    if (D_800BCF98[cur] > 0) {
                        break;
                    }
                }
                if (cur >= 3) {
                    D_800BCED4 |= 0x2000;
                }
                if (D_800BCED4 & 0x4000) {
                    for (cur = 0; cur < 3; cur++) {
                        if (D_800BCF98[cur] & 8) {
                            D_800BCF98[cur] = 4;
                        }
                    }
                }
            }
            if (ret >= 0 && k < 3) {
                D_800BCFA6 = 1;
                for (cur = 0; cur < 5; cur++) {
                    D_80179D38[cur] = D_80179D58[cur];
                }
                ret = Ski_RaceLoop_80121BD8(0x10);
                func_8012C4F8(0);
                func_8012515C(0);
                Ski_ClearFrameBuffers_8011EB8C();
            }
            state = 0;
            sel = 1;
            break;
        case 5:
            if (D_800BCFA6 != 0) {
                for (cur = 0; cur < 5; cur++) {
                    D_80179D38[cur] = D_80179D58[cur];
                }
                ret = Ski_RaceLoop_80121BD8(0x10);
                func_8012C4F8(0);
                func_8012515C(0);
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
            D_800BCFA6 = 0;
            for (cur = 0; cur < 5; cur++) {
                D_80179D38[cur] = D_80179D58[cur];
            }
            ret = Ski_RaceLoop_80121BD8(0x440);
            func_8012C4F8(0);
            func_8012515C(0);
            Ski_ClearFrameBuffers_8011EB8C();
            sel = 2;
            state = 0;
            break;
        }
    } while (state >= 0);
end:
    return ret;
}
