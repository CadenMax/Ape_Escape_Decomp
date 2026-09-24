#include "ctx.h"

typedef struct {
    u8 id;
    s8 cond;
    u8 arg;
    u8 action;
} Entry;

extern u16 D_800EC2FE;
extern s32 (*D_800B0378[])(void);
extern void (*D_800B048C[])(void);
extern void func_80064268(s32 arg0);

void func_80064A38(Entry *list) {
    s32 i;
    Entry *e;
    s32 cur;

    i = 0;
    cur = D_800EC2FE;
    while (1) {
        e = (Entry *)(i * 4 + (s32)list);
        if (cur < e->id)
            return;
        if (e->id != cur) {
    next:
            i++;
            continue;
        }
        if (e->cond > 0) {
            if (D_800B0378[e->cond]() == 0)
                goto next;
        } else {
            if (D_800B0378[-e->cond]() != 0)
                goto next;
        }
        func_80064268(e->arg);
        if (e->action != 0) {
            do { D_800B048C[e->action](); } while (0);
        }
        return;
    }
}
