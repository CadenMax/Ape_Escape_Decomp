#include "ctx.h"

extern void func_8005DF78(void);
extern void Transition_DrawWipe_80079F2C(void);

// func_8005DF78 then Transition_DrawWipe; func_8005D8C0 draws it every frame of exit reason 6 (going through a door).
void func_8007A1AC(void) {
    s32 pad[2];
    (void)pad;
    func_8005DF78();
    Transition_DrawWipe_80079F2C();
}
