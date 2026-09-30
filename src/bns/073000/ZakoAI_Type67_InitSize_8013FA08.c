#include "ctx.h"
#include "zako.h"

typedef struct SubB {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u16 unk8;
} SubB;

extern void Zako_LoadModel_80052058(Zako *, int);
extern void Zako_SetAnimSet_80052154(Zako *, int);

void ZakoAI_Type67_InitSize_8013FA08(Zako *arg0) {
    int temp;

    Zako_LoadModel_80052058(arg0, 0x69);
    Zako_SetAnimSet_80052154(arg0, 0x69);
    temp = arg0->type;
    arg0->turnSpeed = 0x5B;
    arg0->hitAnim = 2;
    arg0->attack = 1;
    switch (temp) {
    case 0x67:
        arg0->size = 0x10;
        arg0->radius = 0x6E;
        arg0->shadowSize = 0x50;
        arg0->collFlags = -0x7DFD;
        arg0->life = 0x1E;
        arg0->state = 1;
        arg0->anim = 0;
        arg0->animFrame = ((SubB *)arg0->animTable)->unk0;
        break;
    case 0x68:
        arg0->size = 0xC;
        arg0->radius = 0x37;
        arg0->shadowSize = 0x28;
        arg0->collFlags = -0x7DFE;
        arg0->life = 0x14;
        arg0->state = 2;
        arg0->anim = 2;
        arg0->animFrame = ((SubB *)arg0->animTable)->unk8;
        break;
    case 0x69:
        arg0->size = 7;
        arg0->radius = 0x1B;
        arg0->shadowSize = 0x14;
        arg0->collFlags = -0x7EFD;
        arg0->life = 2;
        arg0->drops = 0;
        arg0->state = 2;
        arg0->anim = 2;
        arg0->animFrame = ((SubB *)arg0->animTable)->unk8;
        break;
    }
}
