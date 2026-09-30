/* Matrix_Copy_80015F44 - verified byte-identical */
void Matrix_Copy_80015F44(void *a0, void *a1) {
    int v0, v1, a2;

    v0 = *(int *)a1;
    v1 = *((int *)a1 + 1);
    a2 = *((int *)a1 + 2);

    *(int *)a0 = v0;
    *((int *)a0 + 1) = v1;
    *((int *)a0 + 2) = a2;

    v0 = *((int *)a1 + 3);
    v1 = *((int *)a1 + 4);

    *((int *)a0 + 3) = v0;
    *((int *)a0 + 4) = v1;

    v0 = *((int *)a1 + 5);
    v1 = *((int *)a1 + 6);
    a2 = *((int *)a1 + 7);

    *((int *)a0 + 5) = v0;
    *((int *)a0 + 6) = v1;
    *((int *)a0 + 7) = a2;
}
