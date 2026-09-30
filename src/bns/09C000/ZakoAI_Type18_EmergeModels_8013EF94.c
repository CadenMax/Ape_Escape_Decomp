#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

extern void Zako_LoadModel_80052058(Zako *, s32);

void ZakoAI_Type18_EmergeModels_8013EF94(Zako *arg0) {
    s32 temp_v1;
    s32 temp_a1;

    temp_a1 = ((AnimEntry *)arg0->animTable)[arg0->anim].unk2;
    temp_v1 = arg0->animFrame;
    if (temp_v1 == temp_a1 - 0xA) {
        Zako_LoadModel_80052058(arg0, 0xB1);
    } else if (temp_v1 == temp_a1 - 8) {
        Zako_LoadModel_80052058(arg0, 0x18);
    } else if (temp_v1 == temp_a1 - 2) {
        Zako_LoadModel_80052058(arg0, 0xB3);
    }
}
