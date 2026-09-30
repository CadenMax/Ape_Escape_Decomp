#include "ctx.h"
#include "monkey.h"

typedef struct UnkB4DD4 {
    char pad0[0x1C];
    s32 unk1C;
} UnkB4DD4;

typedef struct UnkEC410 {
    char pad0[0x81C0];
    s32 unk81C0;
    char pad81C4[0x8248 - 0x81C4];
    s32 unk8248;
} UnkEC410;

extern Monkey *D_800B4DC8_curMonkey;
extern UnkB4DD4 *D_800B4DD4;
extern UnkEC410 D_800EC410;

extern void func_80034C28(s16, s16 *, s16 *, s16 *, s16 *);
extern void func_80036BF0(s16);
extern void func_800331D0(void);

void func_80035938(s16 arg0) {
    s16 sp18;
    Monkey *p;

    D_800B4DC8_curMonkey->action = 0x32;
    func_80034C28(arg0, &D_800B4DC8_curMonkey->unk242, &sp18, &D_800B4DC8_curMonkey->unk244, &D_800B4DC8_curMonkey->unk246);
    p = D_800B4DC8_curMonkey;
    p->animData = D_800EC410.unk81C0;
    p->animTable = (void *)(D_800EC410.unk8248 + D_800B4DD4->unk1C);
    p->flags.b[0] = 0;
    func_80036BF0(sp18);
    func_800331D0();
}
