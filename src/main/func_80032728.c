/* func_80032728 - verified byte-identical */
void func_80032728(int *arr, int count) {
    int i = 0;
    if (count <= 0) return;
    do {
        *arr = 0;
        i++;
        arr++;
    } while (i < count);
}
