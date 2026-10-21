#include "ctx.h"
#include "zako.h"

typedef struct SubB {
    u16 anim0Start;                     // animTable[0].start
    u16 unk2; // 0x02
    u16 unk4; // 0x04
    u16 unk6; // 0x06
    u16 anim2Start;                     // animTable[2].start
} SubB;

extern void Zako_SetTypeModel_80052058(Zako *, int);
extern void Zako_SetAnimSet_80052154(Zako *, int);

void ZakoAI_Type67_InitSize_8013FA08(Zako *z) {
    int type;

    Zako_SetTypeModel_80052058(z, 0x69);
    Zako_SetAnimSet_80052154(z, 0x69);
    type = z->type;
    z->turnSpeed = 0x5B;
    z->hitAnim = 2;
    z->attack = 1;

    switch (type) {
    case 0x67:
        z->size = 0x10;
        z->radius = 0x6E;
        z->shadowSize = 0x50;
        z->collFlags = -0x7DFD;
        z->life = 0x1E;
        z->state = 1;
        z->anim = 0;
        z->animFrame = ((SubB *)z->animTable)->anim0Start;
        break;
    case 0x68:
        z->size = 0xC;
        z->radius = 0x37;
        z->shadowSize = 0x28;
        z->collFlags = -0x7DFE;
        z->life = 0x14;
        z->state = 2;
        z->anim = 2;
        z->animFrame = ((SubB *)z->animTable)->anim2Start;
        break;
    case 0x69:
        z->size = 7;
        z->radius = 0x1B;
        z->shadowSize = 0x14;
        z->collFlags = -0x7EFD;
        z->life = 2;
        z->drops = 0;
        z->state = 2;
        z->anim = 2;
        z->animFrame = ((SubB *)z->animTable)->anim2Start;
        break;
    }
}
