typedef void (*Constructor)(void);

extern Constructor _ctors[];

void __init_cpp(void) {
    Constructor *constructor = _ctors;

    while (*constructor != 0) {
        (*constructor)();
        constructor++;
    }
}
