extern void __destroy_global_chain(void);
extern void _ExitProcess(void);

extern void (*_dtors[])(void);
extern void (*__console_exit)(void);
extern void (*__stdio_exit)(void);
extern int __atexit_curr_func_80347BFC;
extern int __aborting;
extern void (*__atexit_funcs_8031D210[])(void);

void exit(int status) {
    void (**dtor)(void);

    if (!__aborting) {
        __destroy_global_chain();

        dtor = _dtors;
        while (*dtor != 0) {
            (*dtor)();
            dtor++;
        }

        if (__stdio_exit != 0) {
            __stdio_exit();
            __stdio_exit = 0;
        }
    }

    while (__atexit_curr_func_80347BFC > 0)
        __atexit_funcs_8031D210[--__atexit_curr_func_80347BFC]();

    if (__console_exit != 0) {
        __console_exit();
        __console_exit = 0;
    }

    _ExitProcess();
}
