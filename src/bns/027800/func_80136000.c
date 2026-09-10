#include "ctx.h"

typedef struct {
    short x;
    short y;
    short width;
    short height;
} Rect;

extern Rect D_801389B0;
extern void func_8005D00C(void);
extern void func_80028370(int);
extern void func_80028870(Rect *, int, int, int);
extern void func_800286EC(int);

int func_80136000(void)
{
    Rect rectangle = D_801389B0;

    func_8005D00C();
    func_80028370(1);
    func_80028870(&rectangle, 0, 0, 0);
    func_800286EC(0);
    return 0;
}
