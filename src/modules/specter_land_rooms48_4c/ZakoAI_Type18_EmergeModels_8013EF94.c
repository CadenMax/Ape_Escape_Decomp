#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 start;                          // animTable entry: first frame
    u16 end;                            // animTable entry: last frame
} AnimEntry;

extern void Zako_SetTypeModel_80052058(Zako *, s32);

void ZakoAI_Type18_EmergeModels_8013EF94(Zako *z) {
    s32 frame;
    s32 end;

    end = ((AnimEntry *)z->animTable)[z->anim].end;
    frame = z->animFrame;
    if (frame == end - 0xA) {
        Zako_SetTypeModel_80052058(z, 0xB1);
    } else if (frame == end - 8) {
        Zako_SetTypeModel_80052058(z, 0x18);
    } else if (frame == end - 2) {
        Zako_SetTypeModel_80052058(z, 0xB3);
    }
}
