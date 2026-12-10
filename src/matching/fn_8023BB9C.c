extern char lbl_803180C0[];

void fn_8023BBCC(void);
void fn_80239F34(void* block, void (*callback)(void));

void fn_8023BB9C(void) {
    fn_80239F34(lbl_803180C0, fn_8023BBCC);
}
