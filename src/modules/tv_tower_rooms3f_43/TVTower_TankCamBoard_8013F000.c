#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern SVECTOR D_80144638_boardDir;
extern void Camera_ExitLook_80048450(void);
extern void Camera_EndRadarView_80048768(void);

void TVTower_TankCamBoard_8013F000(void)
{
    D_80144638_boardDir = D_800EC2A0_player.dir;
    Camera_ExitLook_80048450();
    Camera_EndRadarView_80048768();
}
