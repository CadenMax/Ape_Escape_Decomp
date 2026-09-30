#include "ctx.h"

typedef struct {
    u8 unk_0[0x828];
} Unk8010A02C;

extern Unk8010A02C D_80146380_boxers[2];

extern void Boxing_StepAnimScript_8010A02C(Unk8010A02C *);

void Boxing_StepBothAnimScripts_8010A4E8(void) {
    Boxing_StepAnimScript_8010A02C(&D_80146380_boxers[0]);
    Boxing_StepAnimScript_8010A02C(&D_80146380_boxers[1]);
}
