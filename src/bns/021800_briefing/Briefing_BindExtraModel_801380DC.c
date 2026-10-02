#include "ctx.h"

typedef struct Unk80154000 {
    u32 words[14];                      // the file's word table (low half = word offset of a section)
    u16 extraModelOfs;                  // low half of the file word table entry 14: word offset of the room model bound into D_800B4E24_roomModels[4]
} Unk80154000;

extern void *D_800B4E24_roomModels;
extern void RoomModel_Bind_80015C54(void *arg0, u32 *arg1);

void Briefing_BindExtraModel_801380DC(void) {
    Unk80154000 *s = (Unk80154000 *)0x80154000;

    RoomModel_Bind_80015C54((void *)((u8 *)D_800B4E24_roomModels + 0x80), &s->words[s->extraModelOfs]);
}
