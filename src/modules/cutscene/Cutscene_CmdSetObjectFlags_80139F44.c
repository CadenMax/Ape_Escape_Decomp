#include "ctx.h"

typedef struct Unk80139F44 {
    s16 object;                         // object index
    u8 flags;                           // flag byte stored for that object
} Unk80139F44;

extern u8 *D_8013C5E4_objectFlags;

void Cutscene_CmdSetObjectFlags_80139F44(u16 *cmd, Unk80139F44 *args) {
    s32 i;
    s32 count;

    count = (s32)((u32)(*cmd - 2) >> 1);
    for (i = 0; i < count; i++) {
        D_8013C5E4_objectFlags[args[i].object] = args[i].flags;
    }
}
