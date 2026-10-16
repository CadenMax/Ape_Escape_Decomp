#include "ctx.h"
#include "monkey.h"

typedef struct {
    s16 start;                          // animation start frame
    u16 end;                            // animation end frame
    s32 unk04;
} UnkEntry800330E8;

extern Monkey *D_800B4DC8_curMonkey;
extern int Monkey_AnimId_80032EA4(void);

#define MIN(a, b) ((a) < (b) ? (a) : (b))

void Monkey_StepAnim_800330E8(void) {
    D_800B4DC8_curMonkey->animFrame++;
    D_800B4DC8_curMonkey->animFrame = MIN(D_800B4DC8_curMonkey->animFrame, ((UnkEntry800330E8 *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].end + 1);
}
