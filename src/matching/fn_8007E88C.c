typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn80018B80Arg {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0C;
    u8 pad_10[8];
    u32 word_18;
    u32 word_1C;
    u8 pad_20[8];
    int flag_28;
    u32 word_2C;
} Fn80018B80Arg;

typedef struct Fn8007E690Work {
    u8 pad_00[0x0C];
    f32 field_0C;
    Fn80018B80Arg motion;
    u32 field_40;
    u32 field_44;
    f32 field_48;
} Fn8007E690Work;

typedef struct Fn8007E690Inner {
    void *object;
    u8 pad_04[4];
    void *resource;
    u8 pad_0C[0x40];
    Fn8007E690Work *work;
} Fn8007E690Inner;

typedef struct Fn8007E690State {
    u8 pad_00[0x19];
    u8 initialized;
    u8 pad_1A[0xA];
    Fn8007E690Inner *inner;
} Fn8007E690State;

typedef struct Fn8007E690Global {
    u8 pad_00[8];
    u32 flags;
    u8 pad_0C[4];
    f32 value_10;
    f32 value_14;
    u32 value_18;
    f32 value_1C;
} Fn8007E690Global;

extern Fn8007E690Global battle_stage_state;
typedef struct Fn8007E88CContext {
    u32 flags;
    int identifier;
    u32 value;
    f32 values[4];
    u32 value_1C;
    u32 value_20;
    u32 value_24;
} Fn8007E88CContext;

extern void draw_context_init_default(Fn8007E88CContext *context);

extern int battle_character_push_draw_context(Fn80018B80Arg *arg0);
extern void render_texture_select_list(void *resource);
extern void battle_model_reference_draw(Fn8007E690Inner *inner);
extern void battle_character_pop_draw_context(void);

void battle_stage_foreground_motion(Fn8007E690State *state) {
    Fn8007E690Inner *inner = state->inner;
    Fn8007E690Work *work = inner->work;
    Fn8007E88CContext context;

    switch (state->initialized) {
    case 0:
        state->initialized = 1;
        work->field_0C = 0.0f;
        return;
    default:
        break;
    }

    draw_context_init_default(&context);
    if ((battle_stage_state.flags & 0x20000000u) != 0) {
        work->motion.field_00 += battle_stage_state.value_14;
        if (work->motion.field_00 <= -1.0f) {
            work->motion.field_00 = -1.0f;
        }
    } else if ((battle_stage_state.flags & 0x10000000u) != 0) {
        work->motion.field_00 += battle_stage_state.value_14;
        if (work->motion.field_00 >= 0.0f) {
            work->motion.field_00 = 0.0f;
            battle_stage_state.flags &= ~0x10000000u;
        }
    } else {
        work->motion.field_00 = 0.0f;
    }

    if ((battle_stage_state.flags & 0x08000000u) != 0) {
        work->field_40 = 1;
        work->field_44 = battle_stage_state.value_18;
        work->field_48 = battle_stage_state.value_1C;
    } else {
        work->field_40 = 0;
    }

    if (battle_character_push_draw_context(&work->motion) != 0) {
        render_texture_select_list(inner->resource);
        if (work->motion.field_00 > -1.0f) {
            battle_model_reference_draw(inner);
        }
        battle_character_pop_draw_context();
    }
}
