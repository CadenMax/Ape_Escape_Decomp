#ifndef MATRIX_H
#define MATRIX_H

// Matrix helpers (src/game/math/math.c and the ones in src/game/graphics/anim.c).

// src/game/graphics/anim.c
extern void Matrix_FromScale_800147F0(unsigned short *in, unsigned short *out);
extern void Matrix_FromDirXZ_80014824(u16 *dir, u16 *m);
extern void Matrix_FromDir_8001486C(SVECTOR *dir, MATRIX *m);
extern void Matrix_FromDirYAxis_80014AA4(s32 *dir, s32 *up, MATRIX *m, s32 mode);
extern void Matrix_Copy_80015F44(void *dst, void *src);

// src/game/math/math.c
extern void Matrix_Identity_8004639C(void *m);

#endif // MATRIX_H
