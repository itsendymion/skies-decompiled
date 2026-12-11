typedef int s32;

typedef struct {
    char pad[0x28];
} DrawContextReapplyUnkEntry;

extern DrawContextReapplyUnkEntry draw_context_stack[];
extern s32 draw_context_depth;

extern void draw_context_apply(DrawContextReapplyUnkEntry *entry);

/*
 * Re-applies the current (top) render-state stack record through
 * draw_context_apply.
 */
void draw_context_reapply(void) {
    draw_context_apply(&draw_context_stack[draw_context_depth]);
}
