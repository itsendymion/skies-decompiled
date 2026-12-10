typedef unsigned int u32;

extern int text_colour_depth;
extern u32 colour_stack[];
extern u32 text_style[];

void text_colour_stack_pop(int amount) {
    int count;

    if (amount <= 0) {
        return;
    }
    count = text_colour_depth;
    if (count - amount < 0) {
        return;
    }
    count -= amount;
    text_colour_depth = count;
    text_style[0] = colour_stack[count];
}
