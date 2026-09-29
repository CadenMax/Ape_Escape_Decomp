#include "ctx.h"

typedef struct {
    u32 unk0;
    u32 unk4;
} StateInfo;

typedef struct {
    u32 flags;
    u8 pad4[0xC];
    s16 unk10;
    u8 pad12[6];
} Surface;

typedef struct {
    u16 en;
    u16 pad;
    s16 lo;
    s16 hi;
} Range;

typedef struct {
    u8 pad0[0x1E];
    Range r[8];
    u8 pad5E[0x88 - 0x5E];
} Zone;

typedef struct {
    u16 unk0;
    u16 pad2;
    u32 pad4;
} Key;

typedef struct {
    s16 x, y, z;
    u8 pad6[0x38 - 6];
} Spawn;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x2C];
    u16 unk5C;
    u8 pad5E[2];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x12];
    u8 unk78;
    u8 unk79;
    u8 pad7A[2];
    u8 unk7C;
    u8 pad7D[7];
    s16 unk84;
    s16 unk86;
    s16 unk88;
    u8 pad8A[0xC];
    s16 unk96;
    u8 pad98[2];
    s16 unk9A;
    u8 pad9C[0x20];
    s32 unkBC;
    s32 unkC0;
    s32 unkC4;
    u8 padC8[0x1B];
    u8 unkE3;
    s16 unkE4;
    u8 padE6[0xC];
    u16 unkF2;
    u16 unkF4;
    u8 padF6[0x76];
    Key *unk16C;
    u8 pad170[0x9C];
    s32 unk20C;
    u8 pad210[0xC];
    s32 unk21C;
    u8 pad220[2];
    s8 unk222;
    u8 pad223[5];
    u32 unk228;
    u8 pad22C_[0];
    u16 unk22C;
    u8 pad22E[0x1A];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
        } b;
    } unk248;
} Player;

typedef struct {
    u8 pad[0x8134];
    u8 unk8134;
    u8 pad8135[0x8214 - 0x8135];
    Spawn *unk8214;
} Gfx;

extern Player *D_800B4DC8_curMonkey;
extern Surface *D_800B4DC0;
extern Zone *D_800B4DB0;
extern StateInfo D_800AEA20_monkeyActionInfo[];
extern u32 D_800AEC40;
extern s32 D_800AEC3C;
extern Gfx D_800EC410;

extern s32 func_800405E4(s32 a);
extern s32 func_800356E0(void);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern s32 func_80033020(void);
extern s32 func_80033A5C(void);
extern void func_800331D0(void);
extern s32 func_80033240(s32 a);
extern s32 func_80052C6C(s16);
extern void func_80036480(void);
extern void func_800355FC(void);
extern void func_80034F18(u16 arg0, VECTOR *arg1);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern s32 func_80043420(s32, s32, s32);
extern s32 func_800373AC(void);
extern u16 func_80032E50(void);
extern s32 func_80035770(void);
extern s32 func_80033A0C(void);
extern void func_80037570(void);
extern s32 func_800339AC(void);
extern void func_80035800(void);
extern void func_80052CC0(s16, s32);
extern void func_80033E10(void);
extern void func_80033E6C(s16 arg0);
extern int func_80032EA4(void);
extern void func_800343D0(void);
extern void func_8003442C(void);
extern void func_80033CEC(s32 arg0);
extern void func_80037928(void);
extern s32 func_80034A14(s16 index);
extern void func_800378E0(void);
extern void func_8003CC5C(s32);

#define FLAG3(st) ((D_800AEA20_monkeyActionInfo[st].unk4 >> 3) & 1)

void func_8003DC9C(void) {
    VECTOR sp10;
    VECTOR sp20;
    Player *q1;
    Player *q7;
    Surface *s2, *s5, *s8, *s9;
    u32 fl5, fl8, fl9;
    s32 n2, st4, st6, st10;
    u8 c;
    s32 st3;
    Player *pq;
    Surface *s;
    Zone *z;
    s32 n;
    s32 st;
    u32 fl;
    Player **pp;
    Surface **ps;
    Player *p;
    Player *p6;

    p = D_800B4DC8_curMonkey;
    if (D_800B4DC0[p->unkF4].flags & 0x400) {
        if (p->unk79 == 0) {
            if (func_800405E4(1) == 0) {
                goto check;
            }
            Monkey_QueueVoice_80033764(func_800356E0(), 0);
            D_800B4DC8_curMonkey->unk79 = 1;
            D_800B4DC8_curMonkey->unk248.b.b1 = 0;
        } else {
            n = p->unk248.b.b1;
            if (n >= func_80033020()) {
                D_800B4DC8_curMonkey->unk79 = 0;
                D_800B4DC8_curMonkey->unk248.b.b1 = 0;
            } else if (D_800AEC40 % 300 == 0 && func_800405E4(1) == 0) {
                D_800B4DC8_curMonkey->unk248.b.b1++;
            }
        }
    check:
        if (FLAG3(D_800B4DC8_curMonkey->unk78) && func_80033A5C() == 0) {
            if (D_800B4DC8_curMonkey->unk222 > 0) {
                func_800331D0();
            } else {
                func_80033240(0x29);
            }
        }
        {
        Player *p2 = D_800B4DC8_curMonkey;
        s32 st2;
        if (p2->unk78 == 0x29 || FLAG3(st2 = p2->unk78)) {
            if (func_80052C6C(D_800B4DC0[p2->unkF2].unk10 / 100) == 1) {
                u16 t;
                Player *p3;
                func_80036480();
                p3 = D_800B4DC8_curMonkey;
                t = p3->unkF2;
                p3->unkF2 = p3->unkF4;
                p3->unkF4 = t;
                func_800355FC();
            } else {
                Player *p4;
                Player *p5;
                func_80034F18(D_800B4DC8_curMonkey->unkF4, &sp20);
                func_80034F18(D_800B4DC8_curMonkey->unkF2, &sp10);
                p4 = D_800B4DC8_curMonkey;
                p4->unkBC = sp10.vx;
                p4->unkC0 = sp10.vy;
                p4->unkC4 = sp10.vz;
                p4->unk60 = sp10.vx - sp20.vx;
                p4->unk62 = 0;
                p4->unk64 = sp10.vz - sp20.vz;
                func_80030200((SVECTOR *)&p4->unk60, (SVECTOR *)&p4->unk60);
                p5 = D_800B4DC8_curMonkey;
                p5->unk24 = sp20.vx;
                p5->unk28 = sp20.vy + 0x32;
                p5->unk2C = sp20.vz;
                if (!(p5->unk228 & 2) && !(D_800B4DC0[p5->unkF2].flags & 0x400)) {
                    D_800B4DC8_curMonkey->unk28 = func_80043420(p5->unk28, p5->unk28 - 0x32, p5->unk2C);
                }
            }
            if (func_80033A5C() == 0) {
                if (((D_800B4DC8_curMonkey->unk248.w >> 23) & 1) && func_800373AC() != 0x64) {
                    return;
                }
                func_800331D0();
            }
        } else if (p2->unk78 == 0x2A) {
            s16 y;
            s32 m;
            m = p2->unkE3;
            p2->unk28 = p2->unkE4 - m * 100 + m * 4 * m;
            p2->unkE3++;
            q1 = D_800B4DC8_curMonkey;
            y = func_80043420(q1->unk24, q1->unk28, q1->unk2C);
            if (y < q1->unk28) {
                func_80033240(0x2B);
                D_800B4DC8_curMonkey->unk60 = 0x1000;
                D_800B4DC8_curMonkey->unk62 = 0;
                D_800B4DC8_curMonkey->unk64 = 0;
                D_800B4DC8_curMonkey->unk84 = 0;
                D_800B4DC8_curMonkey->unk86 = 0;
                D_800B4DC8_curMonkey->unk88 = 0;
                D_800B4DC8_curMonkey->unk28 = y;
            }
            if (func_80033A5C() == 0) {
                func_800331D0();
            }
        } else if (p2->unk78 == 0x2B) {
            if (func_80033A5C() == 0) {
                func_800331D0();
                return;
            }
        }
        }
        if (!FLAG3(D_800B4DC8_curMonkey->unk78)) {
            return;
        }
    } else {
        if (D_800B4DC0[p->unkF2].flags & 0x40) {
            n2 = D_800B4DC0[p->unkF2].unk10;
            p->unk24 = D_800EC410.unk8214[n2].x;
            p->unk28 = D_800EC410.unk8214[n2].y;
            p->unk2C = D_800EC410.unk8214[n2].z;
            D_800B4DC8_curMonkey->unk28 = func_80043420(p->unk24, p->unk28 - 0x40, p->unk2C);
        }
    }
    p6 = D_800B4DC8_curMonkey;
    if (p6->unk78 == 1 && p6->unk9A-- <= 0) {
        if (!((p6->unk248.w >> 19) & 1)) {
            s32 lim;
            if (p6->unk20C >= 2000) {
                goto rnd;
            }
            lim = 2000 - p6->unk20C;
            if ((u16)(func_80032E50() % 2000) >= lim) {
                goto rnd;
            }
            if ((u16)(func_80032E50() % 10) >= 3) {
                goto rnd;
            }
        }
        {
            s32 a;
            Player *p7 = D_800B4DC8_curMonkey;
            a = p7->unk21C;
            if ((p7->unk248.w >> 19) & 1) {
                Monkey_QueueVoice_80033764(func_80035770(), 0);
            }
            if ((u32)(a - 0x156) < 0x555) {
                D_800B4DC8_curMonkey->unk78 = 0xD;
                func_800331D0();
                return;
            } else if ((u32)(a - 0x556) < 0x555) {
                D_800B4DC8_curMonkey->unk78 = 0x13;
                func_800331D0();
                return;
            } else if ((u32)(a - 0x956) < 0x555) {
                D_800B4DC8_curMonkey->unk78 = 0x10;
                func_800331D0();
                return;
            } else if ((u32)a < 0x2E4 || (u32)(a - 0xD1D) < 0x2E4) {
                D_800B4DC8_curMonkey->unk78 = 0x3A;
            } else {
                goto end1;
            }
            goto after;
        }
    rnd:
        switch (func_80032E50() & 3) {
        case 0:
            D_800B4DC8_curMonkey->unk78 = 0xD;
            break;
        case 1:
            D_800B4DC8_curMonkey->unk78 = 0x10;
            break;
        case 2:
            D_800B4DC8_curMonkey->unk78 = 0x13;
            break;
        case 3:
            D_800B4DC8_curMonkey->unk78 = 0x3A;
            break;
        }
    after:
        func_800331D0();
        return;
    }
    if (func_80033A5C() != 0) {
        if (func_80033A0C() != 0 && D_800B4DC8_curMonkey->unk78 == 0xB && D_800EC410.unk8134 == 3) {
            func_80037570();
            D_800AEC3C = 0;
        }
        st4 = D_800B4DC8_curMonkey->unk78;
        if (st4 == 1 && (D_800AEC40 + D_800B4DC8_curMonkey->unk7C) % 3 == 0 && func_800405E4(1) != 0) {
            if (func_800339AC() != 0 || !((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->unk78].unk4 >> 6) & 1)) {
                Monkey_QueueVoice_80033764(func_800356E0(), 0);
                func_80037570();
            } else {
                D_800B4DC8_curMonkey->unk79 = st4;
                func_80035800();
            }
            return;
        }
        fl5 = D_800B4DC0[D_800B4DC8_curMonkey->unkF4].flags;
        if (fl5 & 0x10000) {
            if (func_80052C6C(D_800B4DC0[D_800B4DC8_curMonkey->unkF4].unk10) == 2) {
                goto call7570;
            }
            if (func_80052C6C(D_800B4DC0[D_800B4DC8_curMonkey->unkF4].unk10) == 1) {
                goto call7570;
            }
            if ((D_800B4DC0[D_800B4DC8_curMonkey->unkF4].flags & 0x10000) && (u16)(func_80032E50() % 20) == 0) {
                func_80052CC0(D_800B4DC0[D_800B4DC8_curMonkey->unkF4].unk10, 3);
            }
            goto tail;
        }
        if (!(fl5 & 0x400)) {
            if (!FLAG3(D_800B4DC8_curMonkey->unk78)) {
                goto tail;
            }
            if (D_800B4DC8_curMonkey->unk222 <= 0) {
            call7570:
                func_80037570();
                goto tail;
            }
        }
        st6 = D_800B4DC8_curMonkey->unk78;
        if (!FLAG3(st6)) {
            goto tail;
        }
        if (D_800B4DC8_curMonkey->unk222 <= 0) {
            goto tail;
        }
        if (st6 == 0x22) {
            if (D_800B4DB0[D_800B4DC8_curMonkey->unk7C].r[1].en != 0 && D_800B4DC8_curMonkey->unk20C >= D_800B4DB0[D_800B4DC8_curMonkey->unk7C].r[1].lo && D_800B4DB0[D_800B4DC8_curMonkey->unk7C].r[1].hi >= D_800B4DC8_curMonkey->unk20C) {
                if (D_800AEC40 % 5 == 0) {
                    func_80033E10();
                }
                goto tail;
            }
        }
        if (D_800B4DC8_curMonkey->unk78 == 0x21) {
            if (D_800B4DB0[D_800B4DC8_curMonkey->unk7C].r[0].en != 0 && D_800B4DC8_curMonkey->unk20C >= D_800B4DB0[D_800B4DC8_curMonkey->unk7C].r[0].lo && D_800B4DB0[D_800B4DC8_curMonkey->unk7C].r[0].hi >= D_800B4DC8_curMonkey->unk20C) {
                func_80033E6C(0);
                goto tail;
            }
        }
        if (D_800B4DC8_curMonkey->unk78 == 0x38) {
            if (D_800B4DB0[D_800B4DC8_curMonkey->unk7C].r[5].en != 0 && D_800B4DC8_curMonkey->unk20C >= D_800B4DB0[D_800B4DC8_curMonkey->unk7C].r[5].lo && D_800B4DB0[D_800B4DC8_curMonkey->unk7C].r[5].hi >= D_800B4DC8_curMonkey->unk20C) {
                func_80033E6C(5);
                goto tail;
            }
        }
        if (D_800B4DC8_curMonkey->unk78 == 0x1C) {
            if (D_800B4DB0[D_800B4DC8_curMonkey->unk7C].r[4].en != 0 && D_800B4DC8_curMonkey->unk20C >= D_800B4DB0[D_800B4DC8_curMonkey->unk7C].r[4].lo && D_800B4DB0[D_800B4DC8_curMonkey->unk7C].r[4].hi >= D_800B4DC8_curMonkey->unk20C) {
                if (D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk0 == D_800B4DC8_curMonkey->unk5C - 10) {
                    func_800343D0();
                }
                goto tail;
            }
        }
        if (D_800B4DC8_curMonkey->unk78 == 0x1B) {
            if (D_800B4DB0[D_800B4DC8_curMonkey->unk7C].r[3].en != 0 && D_800B4DC8_curMonkey->unk20C >= D_800B4DB0[D_800B4DC8_curMonkey->unk7C].r[3].lo && D_800B4DB0[D_800B4DC8_curMonkey->unk7C].r[3].hi >= D_800B4DC8_curMonkey->unk20C) {
                if (D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk0 == D_800B4DC8_curMonkey->unk5C - 0x19) {
                    func_8003442C();
                }
                goto tail;
            }
        }
        if (D_800B4DC8_curMonkey->unk78 == 0x37) {
            if (D_800B4DB0[D_800B4DC8_curMonkey->unk7C].r[7].en != 0 && D_800B4DC8_curMonkey->unk20C >= D_800B4DB0[D_800B4DC8_curMonkey->unk7C].r[7].lo && D_800B4DB0[D_800B4DC8_curMonkey->unk7C].r[7].hi >= D_800B4DC8_curMonkey->unk20C) {
                if ((D_800B4DC8_curMonkey->unk5C - D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk0) % 10 == 3 ||
                    (D_800B4DC8_curMonkey->unk5C - D_800B4DC8_curMonkey->unk16C[func_80032EA4()].unk0) % 10 == 7) {
                    func_80033CEC(3);
                    Monkey_QueueVoice_80033764(0x48, 0);
                }
                goto tail;
            }
        }
        D_800B4DC8_curMonkey->unk222--;
        goto tail;
    }
    if (func_80033A0C() != 0 && D_800EC410.unk8134 != 3) {
        goto call31d0;
    }
    q7 = D_800B4DC8_curMonkey;
    if (q7->unk78 == 0x37) {
        q7->unk222--;
        q7->unk96++;
        if (D_800B4DC8_curMonkey->unk222 <= 0) {
            func_80033CEC(4);
        }
        goto tail31d0;
    }
    if (!(D_800B4DC0[D_800B4DC8_curMonkey->unkF4].flags & 0x400) && FLAG3(D_800B4DC8_curMonkey->unk78) && D_800B4DC8_curMonkey->unk222 <= 0) {
        func_80037570();
        goto tail31d0;
    }
    if (!(D_800B4DC0[D_800B4DC8_curMonkey->unkF4].flags & 0x400) && FLAG3(D_800B4DC8_curMonkey->unk78) && D_800B4DC8_curMonkey->unk222 > 0) {
    call31d0:
        func_800331D0();
        goto tail31d0;
    }
    pp = &D_800B4DC8_curMonkey;
    ps = &D_800B4DC0;
    pq = *pp;
    fl8 = (*ps)[pq->unkF4].flags;
    if (fl8 & 0x10000) {
        if (func_80052C6C((*ps)[pq->unkF4].unk10) != 2) {
            goto tail31d0;
        }
    call7570b:
        func_80037570();
        goto tail31d0;
    }
    c = pq->unk78;
    if (c == 0x27 || c == 0x28 || c == 0x17 || c == 0x18 || c == 0x29) {
        func_80037928();
        return;
    }
    if (((*ps)[pq->unkF2].flags & 0x40) || c == 1) {
    end1:
        func_800331D0();
        do {
            return;
        } while (0);
    }
    st3 = pq->unk78;
    if (FLAG3(st3)) {
        goto f0e0;
    }
    if (pq->unk78 == 0x1C && pq->unk222 <= 0) {
        goto f0e0;
    }
    if (pq->unk78 == 0x37 && pq->unk222 <= 0) {
        goto f0e0;
    }
    if (pq->unk78 == 0x21 && pq->unk222 <= 0) {
        goto f0e0;
    }
    if (pq->unk78 == 0x38 && pq->unk222 <= 0) {
        goto f0e0;
    }
    if (pq->unk78 == 0x1B && pq->unk222 <= 0) {
        goto f0e0;
    }
    if ((fl8 & 4) && pq->unk22C == 0) {
        goto f0e0;
    }
    if (((*ps)[(*pp)->unkF4].flags & 8) && func_80033A0C() == 0 &&
        (*pp)->unk20C < (*ps)[(*pp)->unkF4].unk10) {
        goto f0e0;
    }
    fl9 = D_800B4DC0[D_800B4DC8_curMonkey->unkF4].flags;
    if ((fl9 & 0x8000) && D_800B4DC8_curMonkey->unk20C >= 0x5DD) {
        goto f0e0;
    }
    if ((fl9 & 0x10000) && func_80052C6C(D_800B4DC0[D_800B4DC8_curMonkey->unkF4].unk10) == 2) {
        goto f0e0;
    }
    if (D_800B4DC8_curMonkey->unk79 == 1 && !FLAG3(D_800B4DC8_curMonkey->unk78) && func_80034A14(D_800B4DC8_curMonkey->unkF4) == 0) {
        goto f0e0;
    }
    if (D_800B4DC8_curMonkey->unk78 == 0x37) {
        goto tail31d0;
    }
    if (!(D_800B4DC0[D_800B4DC8_curMonkey->unkF4].flags & 0x10000) && func_80034A14(D_800B4DC8_curMonkey->unkF4) == 0 &&
        (D_800AEC40 + D_800B4DC8_curMonkey->unk7C + 3) % 150 == 0 && func_800405E4(1) == 0) {
        goto f0e0;
    }
    if (D_800B4DC8_curMonkey->unk78 == 0x37 || func_80034A14(D_800B4DC8_curMonkey->unkF4) != 0 || D_800B4DC8_curMonkey->unk20C >= 200) {
        goto tail31d0;
    }
f0e0:
    if (D_800B4DC8_curMonkey->unk78 == 0xB && (u32)(D_800B4DC8_curMonkey->unk20C - 300) >= 0x4B1) {
        goto call7570b;
    }
    func_800378E0();
tail31d0:
    func_800331D0();
tail:
    st10 = D_800B4DC8_curMonkey->unk78;
    if (st10 == 0x1C || st10 == 0x21 || st10 == 0x38) {
        func_8003CC5C(0xAA);
    } else if (st10 == 0xB && func_80033A0C() == 0) {
        func_8003CC5C(0x11C);
    } else if (D_800B4DC8_curMonkey->unk78 == 0x37) {
        func_8003CC5C(0x1FE);
    }
}
