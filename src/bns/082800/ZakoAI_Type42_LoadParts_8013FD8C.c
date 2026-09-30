#include "ctx.h"
#include "zako.h"

typedef struct UnkD80144690 {
    u8 unk00[0x70];
} UnkD80144690;

extern UnkD80144690 D_80144690_type42Parts[4];

extern void ZakoAI_Type42_InitPart_8013F4B0(Zako *, UnkD80144690 *, s32);
extern void ZakoAI_Type42_InitShots_8013FD48(void);

void ZakoAI_Type42_LoadParts_8013FD8C(Zako *arg0) {
    ZakoAI_Type42_InitPart_8013F4B0(arg0, &D_80144690_type42Parts[0], 0x85);
    ZakoAI_Type42_InitPart_8013F4B0(arg0, &D_80144690_type42Parts[1], 0x86);
    ZakoAI_Type42_InitPart_8013F4B0(arg0, &D_80144690_type42Parts[2], 0xB4);
    ZakoAI_Type42_InitPart_8013F4B0(arg0, &D_80144690_type42Parts[3], 0x87);
    arg0->unk8F = 0;
    ZakoAI_Type42_InitShots_8013FD48();
}
