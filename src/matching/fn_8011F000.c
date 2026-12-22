typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct DiscoveryParticleTaskVertex {
    u8 data[0x40];
} DiscoveryParticleTaskVertex;

typedef struct DiscoveryParticleTaskState DiscoveryParticleTaskState;

typedef struct DiscoveryParticleTaskOwner {
    u8 pad_000[0x1C];
    f32 value_01C;
    u8 pad_020[0x30];
    f32 value_050;
    f32 value_054;
    f32 value_058;
    u8 pad_05C[0x10C];
    s16 mode_168;
    u8 pad_16A[0x16];
    s32 timer_180;
    u8 pad_184[0x84];
    s16 next_mode_208;
    u8 pad_20A[0x52];
    DiscoveryParticleTaskState *state_25C;
} DiscoveryParticleTaskOwner;

struct DiscoveryParticleTaskState {
    u32 flags_00;
    s32 kind_04;
    s32 frame_08;
    s32 value_0C;
    s32 count_10;
    s32 value_14;
    s32 pass_18;
    DiscoveryParticleTaskVertex *vertices_1C;
    u8 pad_20[0x4];
    s32 vertex_count_24;
    const f32 *keys_28;
    u8 pad_2C[0xC];
    s32 value_38;
    s32 value_3C;
    DiscoveryParticleTaskOwner *owner_40;
};

typedef struct DiscoveryParticleTaskLink {
    u8 pad_00[0x8];
    DiscoveryParticleTaskOwner *owner_08;
} DiscoveryParticleTaskLink;

typedef struct DiscoveryParticleTaskTask {
    u8 pad_000[0x1D8];
    DiscoveryParticleTaskLink *link_1D8;
} DiscoveryParticleTaskTask;

typedef struct DiscoveryParticleTaskWork {
    u8 pad_00[0x1C];
    DiscoveryParticleTaskState *buffer_1C;
} DiscoveryParticleTaskWork;

typedef struct DiscoveryParticleTaskContext {
    u32 words[10];
} DiscoveryParticleTaskContext;

extern const f32 discovery_particle_keys[5];
extern const f32 lbl_8034A038;
extern const f32 lbl_8034A03C;

extern void discovery_effect_pass(DiscoveryParticleTaskState *state);
extern void discovery_particles_angle_walk(DiscoveryParticleTaskState *state);
extern void discovery_particles_seed(DiscoveryParticleTaskState *state);
extern void discovery_particles_build_quads(DiscoveryParticleTaskState *state);
extern void discovery_step_child_scale(DiscoveryParticleTaskState *state);
extern void discovery_step_position(DiscoveryParticleTaskState *state);
extern void draw_context_init_default(DiscoveryParticleTaskContext *context);
extern s32 draw_context_push(DiscoveryParticleTaskContext *context);
extern void draw_context_pop(s32 value);
extern void primitive_begin_coloured_strip_3d(s32 value);
extern void primitive_draw_coloured_strip_3d(void *entry, s32 value);
extern void primitive_end_coloured_strip_3d(void);

/* Per-frame task for an owner's effect state (mode at +0x168). Mode 0 sets up
   the state block from the work buffer and falls into mode 1, which runs the
   enabled passes (flags 1/2/4/8), draws the vertex list while flag 2 is set
   (clearing it after 30 passes) and finishes after 35 frames once flags 1/2/4
   are clear: flag 0x80000000 moves the owner to mode 2 with its +0x50 triple
   set to 1.0. Mode 2 returns 0; mode 0x100 counts down +0x180 and then enters
   the queued mode at +0x208; any other mode resets to 0. */
s32 discovery_particle_task(DiscoveryParticleTaskTask *task, DiscoveryParticleTaskWork *work)
{
    DiscoveryParticleTaskOwner *owner = task->link_1D8->owner_08;
    DiscoveryParticleTaskState *state = owner->state_25C;
    DiscoveryParticleTaskVertex *vertex;
    s32 count;
    s32 i;
    DiscoveryParticleTaskContext context;

    if (owner == 0) {
        return 0;
    }
    switch (owner->mode_168) {
    case 0: {
        DiscoveryParticleTaskState *fresh = work->buffer_1C;

        owner->state_25C = fresh;
        fresh->flags_00 = 0x011E0105;
        fresh->kind_04 = 2;
        fresh->frame_08 = 0;
        fresh->value_0C = 0;
        fresh->count_10 = 0;
        fresh->value_14 = 0;
        fresh->pass_18 = 0;
        fresh->vertex_count_24 = 250;
        fresh->keys_28 = discovery_particle_keys;
        fresh->value_38 = 8;
        fresh->value_3C = 0;
        fresh->owner_40 = owner;
        owner->mode_168 = 1;
        owner->value_01C = lbl_8034A038;
        state = fresh;
    }
    case 1:
        if (state == 0) {
            break;
        }
        state->frame_08++;
        if (state->flags_00 & 1) {
            discovery_effect_pass(state);
        }
        if (state->flags_00 & 2) {
            if (state->pass_18 != 0) {
                discovery_particles_angle_walk(state);
            } else {
                discovery_particles_seed(state);
            }
            discovery_particles_build_quads(state);
            if (state->flags_00 & 0x80000) {
                draw_context_init_default(&context);
                context.words[7] = 8;
                context.words[8] = 10;
                draw_context_push(&context);
            }
            count = state->vertex_count_24;
            vertex = state->vertices_1C;
            primitive_begin_coloured_strip_3d(1);
            for (i = 0; i < count; i++) {
                primitive_draw_coloured_strip_3d(vertex++, 4);
            }
            primitive_end_coloured_strip_3d();
            if (state->flags_00 & 0x80000) {
                draw_context_pop(0);
            }
            if (++state->pass_18 >= 30) {
                state->flags_00 &= 0xFFFFFFFD;
            }
        }
        if (state->flags_00 & 4) {
            discovery_step_child_scale(state);
        }
        if (state->flags_00 & 8) {
            discovery_step_position(state);
        }
        if (state->frame_08 >= 35 && (state->flags_00 & 7) == 0) {
            state->flags_00 = 0x80000000;
        }
        if (state->flags_00 & 0x80000000) {
            owner->mode_168 = 2;
            owner->value_050 = owner->value_054 = owner->value_058 = lbl_8034A03C;
        }
        break;
    case 2:
        return 0;
    case 0x100:
        if (--owner->timer_180 <= 0) {
            owner->mode_168 = owner->next_mode_208;
            owner->next_mode_208 = -1;
        }
        break;
    default:
        owner->mode_168 = 0;
        break;
    }
    return 1;
}
