#include "ctx.h"
#include "boxer.h"

extern Boxer D_80146380_boxers[2];

extern void Boxing_StepAnimScript_8010A02C(Boxer *);

void Boxing_StepBothAnimScripts_8010A4E8(void) {
    Boxing_StepAnimScript_8010A02C(&D_80146380_boxers[0]);
    Boxing_StepAnimScript_8010A02C(&D_80146380_boxers[1]);
}
