#include "ctx.h"
#include "zako.h"

extern u8 D_80141788_type42Parts[];

extern void ZakoAI_Type42_InitPart_8013D37C(Zako *, u8 *, int);
extern void ZakoAI_Type42_InitShots_8013DC14(void);

void ZakoAI_Type42_LoadParts_8013E464(Zako *arg0) {
    ZakoAI_Type42_InitPart_8013D37C(arg0, D_80141788_type42Parts, 0x85);
    ZakoAI_Type42_InitPart_8013D37C(arg0, D_80141788_type42Parts + 0x70, 0x86);
    ZakoAI_Type42_InitPart_8013D37C(arg0, D_80141788_type42Parts + 0xE0, 0xB4);
    ZakoAI_Type42_InitPart_8013D37C(arg0, D_80141788_type42Parts + 0x150, 0x87);
    arg0->unk8F = 0;
    ZakoAI_Type42_InitShots_8013DC14();
}
