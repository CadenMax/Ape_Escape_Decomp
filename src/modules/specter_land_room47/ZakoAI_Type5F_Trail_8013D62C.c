#include "ctx.h"
#include "zako.h"

extern void Effect_SpawnFrom_8006974C(s32, s32, void *, s32);
extern u8 D_801409FC_effectScripts[];

void ZakoAI_Type5F_Trail_8013D62C(Zako *z) {
    s32 attach;

    attach = z->attach0;
    Effect_SpawnFrom_8006974C(0xCA, attach, D_801409FC_effectScripts, 0);
    Effect_SpawnFrom_8006974C(0xCB, attach, D_801409FC_effectScripts, 0);
}
