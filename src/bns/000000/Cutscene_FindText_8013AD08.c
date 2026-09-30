#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u32 unk4;
} Entry;

extern s32 D_8013C784_textCount;
extern Entry *D_8013C7C8_textEntries;

s32 Cutscene_FindText_8013AD08(u32 id) {
    s32 i;
    s32 n;
    Entry *p;

    if (D_8013C784_textCount > 0) {
        i = 0;
        n = D_8013C784_textCount;
        p = D_8013C7C8_textEntries;
        do {
            if ((id >= p->unk0) && (id <= p->unk2)) {
                return i;
            }
            i++;
            p++;
        } while (i < n);
    }
    return -1;
}
