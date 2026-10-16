#include "ctx.h"
#include "zako.h"

typedef struct SubObj {
    u8 unk0[4];
    u16 anim1Start;                     // animTable[1].start
} SubObj;

extern s32 D_80140D50_regroupFlag;
extern void ZakoAI_Type22_JoinOrbit_8013FF58(void);

void ZakoAI_Type22_CheckRegroup_8014001C(Zako *z) {
    if (D_80140D50_regroupFlag != 0) {
        ZakoAI_Type22_JoinOrbit_8013FF58(); // takes z; it arrives through a0
        z->anim = 1;
        D_80140D50_regroupFlag = 0;
        z->animFrame = ((SubObj *)z->animTable)->anim1Start;
    }
}
