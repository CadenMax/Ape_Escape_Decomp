#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} RECT16;

typedef struct {
    RECT16 clip;
    s16 ofs[2];
    RECT16 tw;
    u16 tpage;
    u8 dtd, dfe, isbg;
    u8 r0, g0, b0;
} DrawEnv;

extern s16 D_8011644C_vramWidth;
extern s16 D_8011644E_vramHeight;
extern u32 LibGpu_get_tw_80109D68(RECT16 *);
extern u32 LibGpu_get_cs_80109C1C(s32, s32);
extern u32 LibGpu_get_ce_80109CB4(s32, s32);
extern u32 LibGpu_get_ofs_80109D4C(s32, s32);
extern u32 LibGpu_get_mode_80109BFC(s32, s32, u32);

void SetDrawEnv_80109794(u8 *dr, DrawEnv *env) {
    u32 *p = (u32 *)dr;
    RECT16 rect;
    s32 len;

    p[1] = LibGpu_get_cs_80109C1C(env->clip.x, env->clip.y);
    p[2] = LibGpu_get_ce_80109CB4((s16)(env->clip.w + env->clip.x - 1), (s16)(env->clip.y + env->clip.h - 1));
    p[3] = LibGpu_get_ofs_80109D4C(env->ofs[0], env->ofs[1]);
    p[4] = LibGpu_get_mode_80109BFC(env->dfe, env->dtd, env->tpage);
    p[5] = LibGpu_get_tw_80109D68(&env->tw);
    p[6] = 0xE6000000;
    len = 7;

    if (env->isbg) {
        rect.x = env->clip.x;
        rect.y = env->clip.y;
        rect.w = env->clip.w;
        rect.h = env->clip.h;
        rect.w = rect.w < 0 ? 0 : (rect.w > D_8011644C_vramWidth - 1 ? D_8011644C_vramWidth - 1 : rect.w);
        rect.h = rect.h < 0 ? 0 : (rect.h > D_8011644E_vramHeight - 1 ? D_8011644E_vramHeight - 1 : rect.h);
        rect.x -= env->ofs[0];
        rect.y -= env->ofs[1];
        p[len++] = 0x60000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
        p[len++] = *(u32 *)&rect.x;
        p[len++] = *(u32 *)&rect.w;
    }

    *(u8 *)((u8 *)p + 3) = len - 1;
}
