/* func_8002EF04 - verified byte-identical */
extern int D_800A9C70[];

void func_8002EF04(int arg0, int arg1) {
    if (arg1 != D_800A9C70[arg0]) {
        D_800A9C70[arg0] = arg1;
    }
}
