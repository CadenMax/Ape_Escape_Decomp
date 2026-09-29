#include "ctx.h"

typedef struct {
    unsigned char pad0[0x60];
    SVECTOR rotation;
} Actor;

extern Actor D_800EC2A0_player;
extern SVECTOR D_80144638;
extern void func_80048450(void);
extern void func_80048768(void);

void func_8013F000(void)
{
    D_80144638 = D_800EC2A0_player.rotation;
    func_80048450();
    func_80048768();
}
