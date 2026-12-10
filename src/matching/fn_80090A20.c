typedef signed short s16;
extern void texcoord_translate_tree(void *object, s16 first, s16 second, int mode);

void texcoord_scroll_tree(void *object, s16 first, s16 second)
{
    if (first != 0 && second != 0) {
        texcoord_translate_tree(object, first, second, 2);
    } else if (first != 0) {
        texcoord_translate_tree(object, first, second, 0);
    } else if (second != 0) {
        texcoord_translate_tree(object, first, second, 1);
    }
}
