#include "ctx.h"

typedef struct {
    u8 pad0[0x4A];
    u8 unk4A;
    u8 unk4B;
    u8 pad4C[4];
    s32 unk50;
    u8 pad54[0x74 - 0x54];
} Item;

typedef struct {
    s32 active;
    Item item;
} Entry;

typedef struct {
    s32 unk0;
    void *prim;
    u32 *ot;
} GfxState;

extern Entry D_8013F458[16];
extern GfxState D_800EC410;
extern MATRIX D_800E7DC0;

extern void func_8013BC68(Item *);
extern void func_8013BE9C(Item *);
extern void func_8013C124(Item *);
extern void func_8013C630(Item *);
extern void func_8013C3A8(Item *);
extern void func_8013A308(Entry *);
extern void func_8013A900(u32 *, MATRIX *, Item *);
extern void Model_Draw_80017CF4(u32 *, MATRIX *, Item *);
extern void func_80017F1C(u32 *, MATRIX *, Item *, s32);

void func_8013A588(void) {
    s32 i;
    Entry *e = D_8013F458;

    for (i = 0; i < 16; i++, e++) {
        if (e->active) {
            Item *item = &e->item;
            switch (e->active) {
            case 1:
                func_8013BC68(item);
                break;
            case 2:
                func_8013BE9C(item);
                break;
            case 3:
                func_8013C124(item);
                break;
            case 5:
                func_8013C630(item);
                break;
            case 4:
                func_8013C3A8(item);
                break;
            }
            func_8013A308(e);
            if (item->unk4A && !item->unk4B) {
                item->unk4A = 0;
                item->unk4B = 1;
                func_8013A900(D_800EC410.ot, &D_800E7DC0, item);
            } else {
                item->unk4B = 0;
                switch (item->unk50) {
                case 0:
                    Model_Draw_80017CF4(D_800EC410.ot, &D_800E7DC0, item);
                    break;
                case 1:
                    func_80017F1C(D_800EC410.ot, &D_800E7DC0, item, 6);
                    break;
                }
            }
        }
    }
}
