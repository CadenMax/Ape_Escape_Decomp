#ifndef MATRIX_H
#define MATRIX_H

// Matrix helpers (src/game/math/math.c and the ones in src/game/graphics/anim.c).

// src/game/graphics/anim.c
extern void Matrix_FromScale_800147F0(unsigned short *in, unsigned short *out);
extern void Matrix_FromDirXZ_80014824(u16 *dir, u16 *m);
extern void Matrix_FromDir_8001486C(SVECTOR *dir, MATRIX *m);
extern void Matrix_FromDirYAxis_80014AA4(s32 *dir, s32 *up, MATRIX *m, s32 mode);
extern void Matrix_Copy_80015F44(void *dst, void *src);
extern void Matrix_RotateY_80014770(s32 angle, MATRIX *out);

// src/game/math/math.c
extern void Matrix_Identity_8004639C(void *m);
extern s32 Math_AngleXZ_80046360(s32 dx, s32 dz);
extern s32 Math_StepToward_800463C4(s32 cur, s32 target, s32 step);
extern s32 Math_Sqrt_800465A4(s32 x);

// src/game/unsorted/func_80046638.c
#ifndef DECLARES_Vec_Length_80046638
extern s32 Vec_Length_80046638(s32 x, s32 y, s32 z);
#endif

#endif // MATRIX_H
