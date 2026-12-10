typedef unsigned int u32;

extern int text_colour_depth;
extern u32 colour_stack[];
extern u32 text_style[];

void text_colour_stack_push(void) {
    int count = text_colour_depth;

    if (count >= 8) {
        return;
    }
    colour_stack[count] = text_style[0];
    text_colour_depth = count + 1;
}
