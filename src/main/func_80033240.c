#include "ctx.h"
#include "monkey.h"

typedef struct UnkB4DD4 {
    char pad0[0x18];
    s32 unk18;
    s32 unk1C;
} UnkB4DD4;

typedef struct UnkEC410 {
    char pad0[0x81BC];
    s32 unk81BC;
    s32 unk81C0;
    char pad81C4[0x8248 - 0x81C4];
    s32 unk8248;
} UnkEC410;

extern Monkey *D_800B4DC8_curMonkey;
extern UnkB4DD4 *D_800B4DD4;
extern UnkEC410 D_800EC410;

extern void func_800331D0(void);

void func_80033240(s32 arg0) {
    if (D_800B4DC8_curMonkey->action != arg0) {
        D_800B4DC8_curMonkey->action = arg0;
        if ((u32) (D_800B4DC8_curMonkey->action - 0x32) < 3U) {
            D_800B4DC8_curMonkey->animData = D_800EC410.unk81C0;
            D_800B4DC8_curMonkey->animTable = (void *)(D_800EC410.unk8248 + D_800B4DD4->unk1C);
        } else if (D_800B4DC8_curMonkey->animData != D_800EC410.unk81BC) {
            D_800B4DC8_curMonkey->animData = D_800EC410.unk81BC;
            D_800B4DC8_curMonkey->animTable = (void *)(D_800EC410.unk8248 + D_800B4DD4->unk18);
            func_800331D0();
        }
        func_800331D0();
    }
}
