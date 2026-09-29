#include "ctx.h"

typedef struct Struct800B4DC8 {
    u8 pad0[0xEC];
    s16 unkEC;
    s16 unkEE;
    s16 unkF0;
    u16 unkF2;
    u16 unkF4;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;
extern s32 func_80038628(s16, s16);
extern u16 func_80032E50(void);
extern s32 func_8003B554(s16 *, s16 *);
extern s32 func_8002FC40(s32);
extern void func_800386B4(void);

void func_80038934(void) {
    s16 sp10;
    s16 sp12;
    s32 cur;
    s32 next;
    s32 tgt;
    Struct800B4DC8 *p;

    p = D_800B4DC8_curMonkey;
    cur = p->unkF2;
    tgt = p->unkEC;
    if (cur == tgt) {
        func_800386B4();
        return;
    }
    next = p->unkF4;
    if (next == tgt) {
        return;
    }
    if (func_80038628((s16) cur, (s16) next) == 0) {
        return;
    }
    if (func_80038628(D_800B4DC8_curMonkey->unkF4, D_800B4DC8_curMonkey->unkF2) == 0) {
        func_800386B4();
        return;
    }
    if ((u16) (func_80032E50() % 10) < 7) {
        return;
    }
    if (func_8003B554(&sp10, &sp12) == 0) {
        return;
    }
    if (sp10 > func_8002FC40(0x2AA)) {
        if (sp10 > sp12) {
            func_800386B4();
        }
    }
}
