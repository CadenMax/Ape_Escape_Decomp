#include "ctx.h"

typedef struct {
    u8 pad0[0x21];
    u8 unk21;
    u8 pad22[6];
} Ent;

extern u16 D_800BCE04;
extern u8 *D_800BCE8C;
extern u8 *D_800BCE90;
extern Ent D_80168970[];
extern u8 D_801360E0[];
extern u8 D_80147450[];
extern void func_8011CD18(s32);
extern void func_8011CCF8(s32, s32);
extern void func_8011CCA8(u8 *);
extern void func_8011CCD8(u8 *);
extern void Boxing_DrawParticle_8010C1C8(Ent *, u8 *, s16);

void Boxing_DrawParticles_8010C420(void) {
    s16 f;
    s16 i;
    u8 *p;
    Ent *e;

    f = D_800BCE04 & 0x1000;
    func_8011CD18(0x800);
    func_8011CCF8(0xA0, 0x80);
    func_8011CCA8(D_801360E0);
    func_8011CCD8(D_801360E0);
    e = D_80168970;
    p = D_800BCE8C + 0xFFC;
    for (i = 0; i < 8; i++) {
        if (e->unk21) {
            Boxing_DrawParticle_8010C1C8(e, p, f);
        }
        e++;
    }
    if (f) {
        func_8011CCA8(D_80147450);
        func_8011CCD8(D_80147450);
        e = D_80168970;
        p = D_800BCE90 + 0xFFC;
        for (i = 0; i < 8; i++) {
            if (e->unk21) {
                Boxing_DrawParticle_8010C1C8(e, p, f);
            }
            e++;
        }
    }
}
