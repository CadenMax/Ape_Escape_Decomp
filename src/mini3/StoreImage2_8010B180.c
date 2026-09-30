#include "ctx.h"

typedef struct Struct80116440 {
    u8 unk00[0x18];
    s32 (*unk18)(void *);
    s32 (*unk1C)(void *, void *);
    s32 (*unk20)(void *, void *);
} Struct80116440;

extern Struct80116440 *D_80116440;
extern u8 D_8011644A;
extern void (*D_80116444)(void *, s32);
extern volatile u32 *D_8011654C;
extern volatile u32 *D_80116550;
extern volatile u32 *D_8011655C;
extern s32 D_80116584;
extern volatile s32 D_80116588;
extern u32 D_801164E0[];
extern char D_801004A8[];
extern char D_801003CC[];
extern char D_801003D8[];
extern char D_80100414[];
extern void func_801088D4(char *, void *);
extern s32 func_80110F90(s32);
extern s32 func_8010AEB0(void);
extern void func_80111220(s32, void (*)(void));
extern void func_8010A990(void);
void D_8010B4AC(void);

typedef struct {
    s16 x, y, w, h;
} RECT16;
extern void D_8010B4AC(void);
static inline void set_alarm(void)
{
    D_80116584 = func_80110F90(-1) + 0xF0;
    D_80116588 = 0;
}

s32 StoreImage2_8010B180(void *rect, void *p)
{
    func_801088D4(D_801003CC, rect);
    set_alarm();
    while ((*D_8011655C & 0x1000000) || !(*D_80116550 & 0x4000000)) {
        if (func_8010AEB0()) {
            return -1;
        }
    }
    func_80111220(2, D_8010B4AC);
    D_80116440->unk1C(rect, p);
    return 0;
}
