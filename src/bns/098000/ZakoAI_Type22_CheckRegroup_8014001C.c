#include "ctx.h"
#include "zako.h"

typedef struct SubObj {
    u8 unk0[4];
    u16 unk4;
} SubObj;

extern s32 D_80140D50_regroupFlag;
extern void ZakoAI_Type22_JoinOrbit_8013FF58(void);

void ZakoAI_Type22_CheckRegroup_8014001C(Zako *arg0) {
    if (D_80140D50_regroupFlag != 0) {
        ZakoAI_Type22_JoinOrbit_8013FF58();
        arg0->anim = 1;
        D_80140D50_regroupFlag = 0;
        arg0->animFrame = ((SubObj *)arg0->animTable)->unk4;
    }
}
