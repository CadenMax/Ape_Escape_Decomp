#include "ctx.h"

typedef struct Unk8013E14C {
    u8 unk_00[0x7C];
    u8 unk_7C[8];
    u8 unk_84;
    u8 unk_85[0x0F];
} Unk8013E14C;

extern Unk8013E14C D_80141D20_seekers[];

extern void SpecterLand_BindModel_8013D440(s32 arg0, void *arg1, void *arg2);

void SpecterLand_BossSeekersInit_8013E14C(void) {
    s32 i;
    Unk8013E14C *p;
    u8 *q;

    i = 7;
    p = D_80141D20_seekers;
    q = D_80141D20_seekers[0].unk_7C;
    do {
        SpecterLand_BindModel_8013D440(2, p, q);
        q[8] = 0;
        i--;
        q += 0x94;
        p++;
    } while (i >= 0);
}
