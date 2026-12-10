extern void texcoord_translate_tree(void* object, short first, short second, void* context);

/* Forwards to texcoord_translate_tree. The fourth argument is used as an integer mode
 * (0 clears `second`, 1 clears `first`) by the callee and all callers. */
void texcoord_translate_tree_forward(void* object, short first, short second, void* context) {
    texcoord_translate_tree(object, first, second, context);
}
