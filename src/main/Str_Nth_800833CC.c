/* Str_Nth_800833CC - verified byte-identical */
unsigned char *Str_Nth_800833CC(unsigned char *arg0, int arg1) {
    int var_v1 = 0;

    if (arg1 <= 0) {
        return arg0;
    }
    do {
        if (*arg0 == 0) {
            var_v1++;
        }
        arg0++;
    } while (var_v1 < arg1);
    return arg0;
}
