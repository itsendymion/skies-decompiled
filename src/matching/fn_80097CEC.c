#pragma fp_contract on
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn80097CECResource {
    unsigned char pad_00[8];
    u32 flags_08;
} Fn80097CECResource;

typedef struct Fn80097CECTableEntry {
    u32 value_00;
    u32 value_04;
} Fn80097CECTableEntry;

typedef struct Fn80097CECOutput {
    unsigned char pad_00[8];
    f32 value_08;
} Fn80097CECOutput;

typedef struct Fn80097CECRecord {
    unsigned char pad_00[8];
    Fn80097CECOutput *output_08;
    unsigned char pad_0C[0x80];
    f32 x_8C;
    f32 y_90;
    f32 value_94;
    unsigned char pad_98[0x1C];
} Fn80097CECRecord;

typedef struct Fn80097CECOwner {
    unsigned char pad_0000[0xBB08];
    s32 field_BB08;
    void *field_BB0C;
    s32 field_BB10;
    s32 count_BB14;
    Fn80097CECRecord *records_BB18;
} Fn80097CECOwner;

extern s32 effect_transition_stage;
extern Fn80097CECResource effect_transition_draw_context;
extern unsigned char effect_transition_camera[];
extern Fn80097CECTableEntry effect_transition_patterns[];
extern Fn80097CECTableEntry random_battle_transition_patterns[];
extern s32 effect_transition_pattern;
extern s32 effect_transition_command_delay;
extern void *effect_transition_command_cursor;
extern void *effect_transition_root_instance;
extern void *effect_transition_instance_buffer;
extern s16 strip_chunk_length;
extern f32 effect_transition_progress;
extern void *effect_transition_batch_buffer;
extern void *effect_transition_vertex_records;
extern Fn80097CECOwner *effect_transition_buffers;
extern void *effect_transition_scatter_params;
extern f32 lbl_80348BE8;
extern f32 lbl_80348BEC;
extern f32 lbl_80348BF0;
extern f32 lbl_80348BF4;
extern f32 lbl_80348BF8;
extern f32 lbl_80348BFC;

extern void chunk_cpu_set_control_flags(s32 mask);
extern void chunk_cpu_set_forced_strip_flags(s32 a, s32 b);
extern void render_camera_set_defaults(void *data);
extern void draw_context_fill_defaults(s32 mode, void *resource);
extern s32 game_rand(void);
extern void effect_transition_buffers_allocate(void);
extern void draw_context_push(void *resource);
extern void effect_command_stream_run(void);
extern void effect_springs_step(void *data, s32 value);
extern void magnitude_with_sign(void *data, s32 value);
extern void effect_model_draw_pieces(void *data);
extern void draw_context_pop(s32 mode);
extern void arena_free_list0_clone(void *block);

static inline s32 fn_80097CEC_body(s32 selection)
{
    Fn80097CECTableEntry *entry;

    switch (effect_transition_stage) {
    case 0:
        chunk_cpu_set_control_flags(0x810);
        chunk_cpu_set_forced_strip_flags(-1, 0x800);
        render_camera_set_defaults(effect_transition_camera);
        draw_context_fill_defaults(1, &effect_transition_draw_context);
        effect_transition_draw_context.flags_08 |= 0x100;
        if (selection < 0) {
            effect_transition_pattern = (s32)(lbl_80348BE8 * (lbl_80348BEC * (f32)game_rand()));
            if (selection == -1) {
                entry = &random_battle_transition_patterns[effect_transition_pattern];
            } else {
                entry = &effect_transition_patterns[effect_transition_pattern];
            }
        } else {
            effect_transition_pattern = selection;
            entry = &effect_transition_patterns[selection];
        }
        strip_chunk_length = entry->value_04;
        effect_transition_progress = lbl_80348BF0;
        effect_transition_command_cursor = (void *)entry->value_00;
        effect_transition_command_delay = 1;
        effect_transition_stage = 1;
        effect_transition_buffers_allocate();
        /* fall through */
    case 1: {
        Fn80097CECOwner *owner;

        draw_context_push(&effect_transition_draw_context);
        effect_command_stream_run();
        effect_springs_step(effect_transition_root_instance, 1);
        owner = effect_transition_buffers;
        if (owner->field_BB08 != 0) {
            s32 count = owner->count_BB14;

            if (count != 0) {
                Fn80097CECRecord *record = owner->records_BB18;

                switch (owner->field_BB10) {
                case 0: {
                    f32 divisor = lbl_80348BF4;

                    while (count > 0) {
                        Fn80097CECOutput *output = record->output_08;
                        f32 x = record->x_8C / divisor;
                        f32 y = record->y_90 / divisor;
                        f32 scale = effect_transition_progress;

                        record->value_94 = scale * (x * x) + scale * (y * y);
                        output->value_08 = record->value_94;
                        record++;
                        count--;
                    }
                    break;
                }
                }
            }
            if (effect_transition_scatter_params != 0) {
                magnitude_with_sign(owner->field_BB0C, owner->field_BB08);
            }
            effect_springs_step(owner->field_BB0C, owner->field_BB08);
        }
        effect_model_draw_pieces(effect_transition_root_instance);
        draw_context_pop(0);
        effect_transition_progress += lbl_80348BF8;
        if (effect_transition_progress >= lbl_80348BFC) {
            effect_transition_stage = 2;
        }
        break;
    }
    case 2:
        arena_free_list0_clone(effect_transition_buffers);
        effect_transition_buffers = 0;
        arena_free_list0_clone(effect_transition_vertex_records);
        effect_transition_vertex_records = 0;
        arena_free_list0_clone(effect_transition_batch_buffer);
        effect_transition_batch_buffer = 0;
        arena_free_list0_clone(effect_transition_instance_buffer);
        effect_transition_instance_buffer = 0;
        effect_transition_stage = 3;
        return 1;
    case 3:
        return 1;
    default:
        break;
    }
    return 0;
}

s32 effect_transition_driver(s32 selection)
{
    return fn_80097CEC_body(selection);
}
