#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} UnkStruct8016F258;

extern UnkStruct8016F258 D_8016F258[];
extern void func_80134A60(s16);

void func_801172AC(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        func_80134A60(D_8016F258[i].unk0);
        func_80134A60(D_8016F258[i].unk2);
    }
}
