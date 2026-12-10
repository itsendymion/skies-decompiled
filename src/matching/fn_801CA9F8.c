typedef int s32;

typedef struct {
    char pad[0x28];
} Unk801CA9F8Entry;

extern Unk801CA9F8Entry draw_context_stack[];
extern s32 draw_context_depth;

extern void draw_context_apply(Unk801CA9F8Entry *entry);

/*
 * Re-applies the current (top) render-state stack record through
 * draw_context_apply.
 */
void draw_context_reapply(void) {
    draw_context_apply(&draw_context_stack[draw_context_depth]);
}
