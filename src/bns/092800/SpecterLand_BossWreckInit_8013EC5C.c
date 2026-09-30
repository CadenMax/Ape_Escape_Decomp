#include "ctx.h"

typedef struct {
    u8 unk00[0x70];
    u8 unk70[0x8];
    u8 unk78;
} UnkStruct8013EC5C;

extern UnkStruct8013EC5C D_801421C0_wreck;
extern void SpecterLand_BindModel_8013D440(s32, void*, void*);

void SpecterLand_BossWreckInit_8013EC5C(void) {
    SpecterLand_BindModel_8013D440(3, &D_801421C0_wreck, &D_801421C0_wreck.unk70);
    D_801421C0_wreck.unk78 = 0;
}
