#include "ctx.h"

typedef struct {
    char unk0[4];
} Name;

typedef struct {
    Name name;
    char unk4[20];
} Buf;

typedef struct {
    Name name;
    void *unk4;
    s32 unk8;
} Entry;

extern u32 D_800E3950[];
extern void D_80136B70(void);

extern void func_8001231C(void);
extern void func_80012964(s32);
extern void func_80025C80(s32, void *);
extern void func_80012360(s32, void *, void *, s32);
extern void func_8001256C(s32);

s32 func_80136A50(void) {
    Buf buf;
    Entry entry;
    u32 *p;

    if (D_800E3950[0] & 0x10000) {
        func_8001231C();
        func_80012964(0);
    }
    func_80025C80(0x18, &buf);
    p = &D_800E3950[0x11];
    entry.name = buf.name;
    entry.unk4 = (void *)D_80136B70;
    entry.unk8 = 2;
    func_80012360(0xE, &D_800E3950[0x1C], p, 0);
    func_80012360(2, &entry, p, 0);
    func_80012360(1, 0, p, 0);
    func_80012360(0x20, &entry, p, 0);
    func_8001256C(0);
    return 0;
}
