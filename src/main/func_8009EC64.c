#include "ctx.h"

typedef struct {
    u8 pad[0xC];
    s32 offset;
    u8 *data;
    u8 pad14[0xF0];
    s16 value;
    u8 pad106[0x1A];
} Entry;

extern Entry D_800F5B80[];

void func_8009EC64(u8 index) {
    Entry *entry = D_800F5B80;
    u8 *ptr;

    entry = &entry[index];
    ptr = entry->data + entry->offset;
    entry->value = (ptr[3] << 8) | ptr[2];
    entry->offset += 4;
}
