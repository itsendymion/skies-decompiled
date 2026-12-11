typedef unsigned int u32;
typedef int s32;

typedef struct DiscoveryEffectPassState {
    u32 flags_00;
    unsigned char pad_04[0x14];
    s32 frame_18;
    void *list_1C;
    void *output_20;
    s32 count_24;
} DiscoveryEffectPassState;

typedef struct DiscoveryEffectPassContext {
    u32 words[9];
} DiscoveryEffectPassContext;

extern void discovery_particles_move_fade(DiscoveryEffectPassState *state);
extern void discovery_particles_spawn(DiscoveryEffectPassState *state);
extern void discovery_particles_segments(DiscoveryEffectPassState *state);
extern void draw_context_init_default(void *context);
extern void draw_context_push(void *context);
extern void draw_context_pop(int value);
extern void primitive_begin_coloured_strip_3d(int value);
extern void primitive_draw_coloured_strip_3d(void *entry, int value);
extern void primitive_end_coloured_strip_3d(void);

void discovery_effect_pass(DiscoveryEffectPassState *state)
{
    void *entry;
    void *current;
    s32 count;
    s32 i;
    s32 frame;
    DiscoveryEffectPassContext context;

    if (state->frame_18 != 0) {
        discovery_particles_move_fade(state);
    } else {
        discovery_particles_spawn(state);
    }
    discovery_particles_segments(state);

    if ((state->flags_00 & 0x80000) != 0) {
        draw_context_init_default(&context);
        context.words[7] = 8;
        context.words[8] = 10;
        draw_context_push(&context);
    }

    count = state->count_24;
    entry = state->list_1C;
    primitive_begin_coloured_strip_3d(1);
    for (i = 0; i < count; i++) {
        current = entry;
        entry = (unsigned char *)entry + 0x40;
        primitive_draw_coloured_strip_3d(current, 4);
    }
    primitive_end_coloured_strip_3d();

    if ((state->flags_00 & 0x80000) != 0) {
        draw_context_pop(0);
    }

    frame = state->frame_18 + 1;
    state->frame_18 = frame;
    if (frame >= 15) {
        state->flags_00 |= 2;
        state->flags_00 &= ~0x40001u;
        discovery_particles_move_fade(state);
        discovery_particles_segments(state);
        state->frame_18 = 0;
    }
}
