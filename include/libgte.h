// libgte.h: Sony's Psy-Q libgte functions the game calls (rotation and transformation matrices, sine and
// cosine, square roots, vector normalisation), with the prototypes of Psy-Q's LIBGTE.H
// (~/ape-tools/psyq/v45/INCLUDE). The GTE types (MATRIX, VECTOR, SVECTOR, CVECTOR, DVECTOR) are in ctx.h.
// Keep this header C89 and GCC 2.7.2-clean, like ctx.h.
#ifndef LIBGTE_H
#define LIBGTE_H

// Functions, with the prototypes of Psy-Q's LIBGTE.H (~/ape-tools/psyq/v45/INCLUDE; MINI3 links Psy-Q 4.1, whose
// LIBGTE.H declares them the same way), for the ones the game calls. Sony's long / u_long / u_short / u_char /
// short are spelled s32 / u32 / u16 / u8 / s16 (same sizes and signedness). A file whose shipped code calls
// one with another type declares it itself, and its prototype here is wrapped in #ifndef DECLARES_<name>
// (docs/naming.md, Code style).
void InitGeom(); // no prototype in Sony's header either
MATRIX *MulMatrix0(MATRIX *m0, MATRIX *m1, MATRIX *m2);
#ifndef DECLARES_MulMatrix
MATRIX *MulMatrix(MATRIX *m0, MATRIX *m1);
#endif
MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
#ifndef DECLARES_ApplyMatrix
VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
#endif
VECTOR *ApplyRotMatrix(SVECTOR *v0, VECTOR *v1);
#ifndef DECLARES_ApplyMatrixLV
VECTOR *ApplyMatrixLV(MATRIX *m, VECTOR *v0, VECTOR *v1);
#endif
#ifndef DECLARES_ApplyMatrixSV
SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v0, SVECTOR *v1);
#endif
#ifndef DECLARES_RotMatrix
MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);
#endif
#ifndef DECLARES_RotMatrixYXZ
MATRIX *RotMatrixYXZ(SVECTOR *r, MATRIX *m);
#endif
#ifndef DECLARES_RotMatrixZYX
MATRIX *RotMatrixZYX(SVECTOR *r, MATRIX *m);
#endif
#ifndef DECLARES_RotMatrixX
MATRIX *RotMatrixX(s32 r, MATRIX *m);
#endif
#ifndef DECLARES_RotMatrixY
MATRIX *RotMatrixY(s32 r, MATRIX *m);
#endif
MATRIX *RotMatrixZ(s32 r, MATRIX *m);
#ifndef DECLARES_ScaleMatrix
MATRIX *ScaleMatrix(MATRIX *m, VECTOR *v);
#endif
#ifndef DECLARES_ScaleMatrixL
MATRIX *ScaleMatrixL(MATRIX *m, VECTOR *v);
#endif
#ifndef DECLARES_CompMatrix
MATRIX *CompMatrix(MATRIX *m0, MATRIX *m1, MATRIX *m2);
#endif
void MatrixNormal(MATRIX *m, MATRIX *n);
#ifndef DECLARES_SetRotMatrix
void SetRotMatrix(MATRIX *m);
#endif
#ifndef DECLARES_SetColorMatrix
void SetColorMatrix(MATRIX *m);
#endif
#ifndef DECLARES_SetTransMatrix
void SetTransMatrix(MATRIX *m);
#endif
void SetBackColor(s32 rbk, s32 gbk, s32 bbk);
void SetFarColor(s32 rfc, s32 gfc, s32 bfc);
void SetGeomOffset(s32 ofx, s32 ofy);
void SetGeomScreen(s32 h);
s32 ReadGeomScreen(); // no prototype in Sony's header either
#ifndef DECLARES_RotTransPers
s32 RotTransPers(SVECTOR *v0, s32 *sxy, s32 *p, s32 *flag);
#endif
#ifndef DECLARES_RotTrans
void RotTrans(SVECTOR *v0, VECTOR *v1, s32 *flag);
#endif
#ifndef DECLARES_RotTransSV
void RotTransSV(SVECTOR *v0, SVECTOR *v1, s32 *flag);
#endif
#ifndef DECLARES_DpqColor
void DpqColor(CVECTOR *v0, s32 p, CVECTOR *v1);
#endif
VECTOR *Square0(VECTOR *v0, VECTOR *v1);
s32 NormalClip(s32 sxy0, s32 sxy1, s32 sxy2);
s32 AverageZ3(s32 sz0, s32 sz1, s32 sz2);
#ifndef DECLARES_VectorNormal
s32 VectorNormal(VECTOR *v0, VECTOR *v1);
#endif
#ifndef DECLARES_VectorNormalS
s32 VectorNormalS(VECTOR *v0, SVECTOR *v1);
#endif
#ifndef DECLARES_VectorNormalSS
s32 VectorNormalSS(SVECTOR *v0, SVECTOR *v1);
#endif
#ifndef DECLARES_SquareRoot0
s32 SquareRoot0(s32 a);
#endif
#ifndef DECLARES_gteMIMefunc
void gteMIMefunc(SVECTOR *otp, SVECTOR *dfp, s32 n, s32 p);
#endif
#ifndef DECLARES_rcos
int rcos(int a);
#endif
#ifndef DECLARES_rsin
int rsin(int a);
#endif
s32 ratan2(s32 y, s32 x);

#endif // LIBGTE_H
