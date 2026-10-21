#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} RECT16;

typedef struct {
    RECT16 clip;
    s16 ofs[2];
    RECT16 tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
} DrawEnv;

typedef struct {
    u32 tag;
    u32 code[15];
} DrEnv;

extern s16 D_8011644C_vramWidth;
extern s16 D_8011644E_vramHeight;
extern u32 LibGpu_get_cs_80109C1C(s16, s16);
extern u32 LibGpu_get_ce_80109CB4(s16, s16);
extern u32 LibGpu_get_ofs_80109D4C(s16, s16);
extern u32 LibGpu_get_mode_80109BFC(s32, s32, s32);
extern u32 LibGpu_get_tw_80109D68(RECT16 *);

#define LIMIT(v, max) ((v) < 0 ? 0 : ((v) > (max) - 1 ? (max) - 1 : (v)))

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_13C0 (0x80029730): builds the DR_ENV packet PutDrawEnv sends.
void LibGpu_SetDrawEnv2_8010998C(u8 *d, DrawEnv *env) {
    u32 *dr = (u32 *)d;
    s32 n;
    RECT16 r;

    dr[1] = LibGpu_get_cs_80109C1C(env->clip.x, env->clip.y);
    dr[2] = LibGpu_get_ce_80109CB4(env->clip.w + env->clip.x - 1, env->clip.y + env->clip.h - 1);
    dr[3] = LibGpu_get_ofs_80109D4C(env->ofs[0], env->ofs[1]);
    dr[4] = LibGpu_get_mode_80109BFC(env->dfe, env->dtd, env->tpage);
    dr[5] = LibGpu_get_tw_80109D68(&env->tw);
    dr[6] = 0xE6000000;
    n = 7;

    if (env->isbg) {
        r.x = env->clip.x;
        r.y = env->clip.y;
        r.w = env->clip.w;
        r.h = env->clip.h;
        r.w = LIMIT(r.w, D_8011644C_vramWidth);
        r.h = LIMIT(r.h, D_8011644E_vramHeight);

        if ((r.x & 0x3F) || (r.w & 0x3F)) {
            r.x -= env->ofs[0];
            r.y -= env->ofs[1];
            dr[n++] = 0x60000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            dr[n++] = *(u32 *)&r.x;
            dr[n++] = *(u32 *)&r.w;
        } else {
            dr[n++] = 0x02000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            dr[n++] = *(u32 *)&r.x;
            dr[n++] = *(u32 *)&r.w;
        }
    }

    *(u8 *)((u8 *)dr + 3) = n - 1;
}
