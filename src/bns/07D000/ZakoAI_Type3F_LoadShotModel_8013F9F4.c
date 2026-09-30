#include "ctx.h"

extern void ZakoAI_Type3F_InitPart_8013D168(void *a, void *b, int c);
extern void ZakoAI_Type3F_InitShots_8013DB38(void);
extern u8 D_80141F90_type3FShellModel[];

void ZakoAI_Type3F_LoadShotModel_8013F9F4(void *arg0) {
    ZakoAI_Type3F_InitPart_8013D168(arg0, D_80141F90_type3FShellModel, 0xA0);
    ZakoAI_Type3F_InitShots_8013DB38();
}
