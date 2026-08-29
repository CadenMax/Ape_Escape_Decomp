#include "ctx.h"

typedef struct Unk8016F3F4 {
    u8 pad0[0x180];
    s32 unk180;
    s32 unk184;
    s32 unk188;
    s32 unk18C;
    u8 pad190[0x1AA - 0x190];
    s16 unk1AA;
    s16 unk1AC;
} Unk8016F3F4;

typedef struct Unk80170F00 {
    u8 pad0[0x18];
    s32 unk18;
} Unk80170F00;

extern Unk8016F3F4 *D_8016F3F4;
extern Unk80170F00 D_80170F00;
extern s16 D_8016E370[24][51];
extern s32 D_8016ED00[127][3];

extern void func_8011D5A8(void);
extern void func_8011D5B8(void);
extern void func_801292F4(s32);

void func_801273A4(void) {
    Unk80170F00 *p = &D_80170F00;
    s16 i;
    s16 j;

    D_8016F3F4->unk18C = 0;
    D_8016F3F4->unk184 = 0;
    D_8016F3F4->unk180 = 0;
    D_8016F3F4->unk1AA = 0;
    D_8016F3F4->unk1AC = 0;
    func_8011D5A8();
    func_801292F4(p->unk18);
    func_8011D5B8();
    for (j = 0; j < 0x18; j++) {
        for (i = 0; i < 0x32; i++) {
            D_8016E370[j][i] = 0;
        }
    }
    for (j = 0; j < 0x7F; j++) {
        for (i = 0; i < 3; i++) {
            D_8016ED00[j][i] = 0;
        }
    }
}
