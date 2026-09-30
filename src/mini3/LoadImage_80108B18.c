#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    void (*unk8)(s32, s32, s32, s32);
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} Unk80116440;

extern Unk80116440 *D_80116440;
extern char D_801003C0[];
extern char D_801003CC[];
extern void func_801088D4(char *, s32);

void LoadImage_80108B18(s32 arg0, s32 arg1) {
    func_801088D4(D_801003C0, arg0);
    D_80116440->unk8(D_80116440->unk20, arg0, 8, arg1);
}

void func_80108B78(s32 arg0, s32 arg1) {
    func_801088D4(D_801003CC, arg0);
    D_80116440->unk8(D_80116440->unk1C, arg0, 8, arg1);
}
