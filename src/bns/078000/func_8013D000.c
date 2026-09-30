#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern SVECTOR D_80141730;
extern void func_80048450(void);
extern void func_80048768(void);

void func_8013D000(void)
{
    D_80141730 = D_800EC2A0_player.dir;
    func_80048450();
    func_80048768();
}
