#include "ctx.h"

typedef struct {
    u8 pad[0xC];
    s32 offset;
    u8 *data;
    u8 pad14[0xF0];
    s16 value;
    u8 pad106[0x1A];
} Entry;

extern Entry D_8016F3F8[];

void func_80124838(u8 index) {
    Entry *entry = D_8016F3F8;
    u8 *ptr;

    entry = &entry[index];
    ptr = entry->data + entry->offset;
    entry->value = (ptr[3] << 8) | ptr[2];
    entry->offset += 4;
}
