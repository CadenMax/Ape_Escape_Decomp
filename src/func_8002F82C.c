/* func_8002F82C - verified byte-identical */
extern void func_8002F230(void);
extern void func_8002F280(int, void *);
extern void func_8002F250(void);
extern int D_800B8B30;

int func_8002F82C(void) {
    func_8002F230();
    func_8002F280(1, &D_800B8B30);
    func_8002F250();
    return 1;
}
