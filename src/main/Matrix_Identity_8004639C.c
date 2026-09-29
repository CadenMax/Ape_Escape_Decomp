/* Matrix_Identity_8004639C - verified byte-identical */
/* Sets a MATRIX to identity (diagonal 0x1000 = 1.0) with zero translation. */
void Matrix_Identity_8004639C(void *arg0) {
    int *p = (int *)arg0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[1] = 0;
    p[3] = 0;
    p[0] = 0x1000;
    p[2] = 0x1000;
    p[4] = 0x1000;
}
