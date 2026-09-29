#include "ctx.h"

typedef struct {
    s16 type;
    s16 pad2;
    s16 pad4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    u8 padC[6];
    s16 unk12;
    u8 pad14[4];
} Obj;

typedef struct {
    s16 count;
    s16 pad;
    s16 start;
    s16 pad6;
} Group;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Entry;

typedef struct {
    char pad0[0x812C];
    u16 unk812C;
    u16 unk812E;
    char pad8130[0xF4];
    Group *unk8224;
    Obj *unk8228;
} GameState;

extern GameState D_800EC410;
extern Entry *D_800AF948[];

extern s32 func_8009640C(s16);
extern s16 Save_ProgressByte_8009648C(s16);

s32 func_8005B338(void) {
    Entry *e;
    Entry *tbl;
    Group *grp;
    Obj *o;
    s32 i, j;

    if (D_800EC410.unk812C != 0x20) {
        tbl = D_800AF948[D_800EC410.unk812E];
        if (tbl == 0)
            return 0;
        for (i = 0; tbl[i].unk0 != 0; i++) {
            grp = &D_800EC410.unk8224[i];
            for (j = 0; j < grp->count; j++) {
                o = &D_800EC410.unk8228[grp->start + j];
                switch (o->type) {
                case 0x22:
                    if (func_8009640C(o->unk12) != 0)
                        o->unk8 = 1;
                    break;
                case 0x32:
                    o->unk8 = Save_ProgressByte_8009648C(o->unkA);
                    break;
                }
            }
        }
    }
    return 0;
}
