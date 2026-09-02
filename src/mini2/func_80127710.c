#include "ctx.h"

typedef struct {
    s32 unk0;
    void *unk4;
    u32 unk8;
} Unk8016ED00;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
} Unk8016F300;

typedef struct {
    u8 unk00[0x1C];
    u16 unk1C;
    u8 unk1E[0x17];
    u8 unk35;
} Unk80170F00;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
} FileHeader;

extern Unk8016ED00 D_8016ED00[];
extern Unk8016F300 D_8016F300[];
extern Unk80170F00 D_80170F00;
extern void func_80126ED8(s32, u32, u32, u32);

s16 func_80127710(u32 arg0, FileHeader *arg1, u32 arg2) {
    Unk80170F00 *p = &D_80170F00;
    u32 sector;
    s32 i;
    s32 ret;

    if (!(arg0 & 3) && !((u32)arg1 & 3) && arg2 <= 0x80000 && !(arg2 & 0xF)) {
        sector = arg1->unk4;
        if (arg1->unkC == 0x64685353) {
            if (p->unk1C != 0) {
                if (++p->unk35 <= 0x20) {
                    D_8016F300[p->unk35 - 1].unk0 = arg0;
                    D_8016F300[p->unk35 - 1].unk4 = sector;
                    D_8016F300[p->unk35 - 1].unk8 = arg2;
                } else {
                    p->unk35--;
                    ret = -1;
                    goto end;
                }
            } else if (sector != 0) {
                func_80126ED8(0, arg0, sector, arg2);
            } else {
                p->unk1C = 0;
            }

            for (i = 0; (u8)i < 0x7F; i++) {
                if (D_8016ED00[(u8)i].unk0 == 0) {
                    D_8016ED00[(u8)i].unk0 = 1;
                    D_8016ED00[(u8)i].unk4 = arg1;
                    D_8016ED00[(u8)i].unk8 = arg2 >> 3;
                    break;
                }
            }
            ret = i & 0xFF;
        } else {
            ret = -1;
        }
    } else {
        ret = -1;
    }
end:
    return ret;
}
