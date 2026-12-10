typedef unsigned char u8;

extern void texcoord_translate_ninja_tree(void *object, int first, int second, int mode);
extern void fn_80231A18(void);
extern void fn_8024DA8C(void);

void texcoord_translate_tree(void *object, int first, int second, int mode) {
    if (mode == 0) {
        second = 0;
    } else if (mode == 1) {
        first = 0;
    }

    texcoord_translate_ninja_tree((u8 *)object + 8, first, second, mode);
    fn_80231A18();
    fn_8024DA8C();
}
