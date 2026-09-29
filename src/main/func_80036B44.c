#include "ctx.h"

typedef struct Struct800B4DC8 {
    char pad[0xF0];
    s16 unkF0;
    char pad2[0x248 - 0xF0 - 2];
    s32 unk248;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;
extern void func_80033088(void *arg0);
extern void func_800392BC(void);

void func_80036B44(void) {
    D_800B4DC8_curMonkey->unkF0 = 0;
    D_800B4DC8_curMonkey->unk248 = (s32) (((D_800B4DC8_curMonkey->unk248 | 0x40000000) & 0xFFFCFFFF) | 0x20000);
    func_80033088(D_800B4DC8_curMonkey);
    func_800392BC();
}
