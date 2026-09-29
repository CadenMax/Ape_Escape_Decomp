#include "ctx.h"

typedef struct {
    u8 pad[0x10];
    s8 timer, pad11, object, type;
} Entry;

typedef struct {
    u8 pad[0xE0];
    u32 flags;
} Object;

extern s32 D_80144F30;
extern Entry *D_80144F34;
extern Object D_800E6A20_zako[];
extern s32 (*D_80144950[])(Entry *);

void func_8013DAFC(void) {
    s32 i = 0;

    if (i < D_80144F30) {
        do {
            Entry *entry = &D_80144F34[i];

            if (entry->timer != 0) {
                entry->timer--;
                if (entry->timer != 0 && !((D_800E6A20_zako[entry->object].flags >> 2) & 1)) {
                    D_80144950[entry->type](entry);
                }
            }
            i++;
        } while (i < D_80144F30);
    }
}
