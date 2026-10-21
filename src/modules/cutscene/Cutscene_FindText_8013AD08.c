#include "ctx.h"
#include "cutscene.h"

extern s32 D_8013C784_textCount;
extern CutTextEntry *D_8013C7C8_textEntries;

s32 Cutscene_FindText_8013AD08(u32 id) {
    s32 i;
    s32 n;
    CutTextEntry *p;

    if (D_8013C784_textCount > 0) {
        i = 0;
        n = D_8013C784_textCount;
        p = D_8013C7C8_textEntries;
        do {
            if ((id >= p->from) && (id <= p->to)) {
                return i;
            }

            i++;
            p++;
        } while (i < n);
    }

    return -1;
}
