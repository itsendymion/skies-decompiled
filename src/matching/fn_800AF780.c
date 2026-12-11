typedef float f32;
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct ScreenTransitionGridDrawEntry {
    f32 x;
    f32 y;
    f32 depth;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
} ScreenTransitionGridDrawEntry;

typedef struct ScreenTransitionGridDrawState {
    u32 flags;
    ScreenTransitionGridDrawEntry *entries;
    u16 count;
    u16 field_0a;
    u16 field_0c;
    u16 limit;
    u32 sequence;
    f32 scale;
    f32 default_depth;
} ScreenTransitionGridDrawState;

extern unsigned char screen_transition_render[0x98];
extern ScreenTransitionGridDrawState screen_transition_grid;
extern const f32 lbl_80348E80;
extern const f32 lbl_80348E84;
extern const f32 lbl_80348E88;

extern void draw_context_push(void *source);
extern void capture_copy_frame(void);
extern void render_texture_bind_by_key(void *resource);
extern void primitive_textured_strip_2d(ScreenTransitionGridDrawEntry *entries, int count, int mode);
extern void screen_transition_release(void);
extern void draw_context_pop(void *destination);

void screen_transition_grid_draw(void) {
    int offset;
    int i;
    int entry_count;
    u32 sequence;
    ScreenTransitionGridDrawEntry *entry;
    ScreenTransitionGridDrawState *grid;
    ScreenTransitionGridDrawState *state;
    f32 dx;
    f32 scale;
    f32 dy;
    f32 distance;

    draw_context_push(&screen_transition_render[4]);
    state = &screen_transition_grid;
    if (state->sequence == 0) {
        capture_copy_frame();
    }

    grid = &screen_transition_grid;
    entry_count = grid->count * grid->count * 4;
    i = 0;
    offset = 0;
    while (i < entry_count) {
        entry = (ScreenTransitionGridDrawEntry *)((unsigned char *)grid->entries + offset);
        scale = grid->scale;
        dx = scale * (entry->x - lbl_80348E80);
        dy = scale * (entry->y - lbl_80348E84);
        dx *= dx;
        dy *= dy;
        distance = dx + dy;
        if (distance != lbl_80348E88) {
            entry->depth = grid->default_depth / distance;
        } else {
            entry->depth = grid->default_depth;
        }

        if (i % 4 == 3) {
            render_texture_bind_by_key((void *)0x1869E);
            primitive_textured_strip_2d(&grid->entries[i - 3], 4, 0);
        }
        offset += sizeof(ScreenTransitionGridDrawEntry);
        i++;
    }

    sequence = screen_transition_grid.sequence + 1;
    screen_transition_grid.sequence = sequence;
    if (sequence >= screen_transition_grid.limit) {
        screen_transition_release();
    }
    draw_context_pop(0);
}
